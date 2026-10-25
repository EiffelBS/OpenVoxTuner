// TessitureEstimator.h
// OpenVoxTuner DSP module
// Copyright (C) 2026 EiffelBS. Licensed under AGPLv3.



#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <cmath>

namespace ovtdsp
{
    /**
     * Measures the tessitura (the singable range) of a voice from the stream of
     * F0 detections, and answers which Voice Type register fits it.
     *
     * The contract is deliberately the same as KeyDetector's: addDetection() on every
     * analysis hop with the block duration, getEstimate() returns true ONLY when the
     * answer is stable AND confident, so a caller never flaps the register.
     *
     * Why it is written this way (the product rule the class implements):
     *   - The goal is to keep as little of the voice as possible OUTSIDE the applied
     *     range, not to enclose everything the singer ever touches. A single fry note
     *     at 40 Hz must NOT freeze the low edge for a minute. So the edges are two
     *     quantile trackers (a fast-outside / slow-inside pair), never raw min/max:
     *       * outside -> the edge approaches the new measurement with a ~1 s time
     *         constant, so leaving the applied band widens it within seconds;
     *       * inside  -> the edge relaxes toward the running centre of the voice with
     *         the long window time constant, which is what keeps the estimate on the
     *         bulk of the voice instead of its extremes.
     *   - A register is only proposed when it CONTAINS the measured edges within a
     *     small tolerance AND is not narrower than the measured span; the best one is
     *     the band that leaves the least voice outside, and on equal score the lowest
     *     band wins (Baritone and Tenor overlap heavily, so a deterministic rule is
     *     required - see bestFit). Universal is never "chosen" as an apply
     *     target from the fit test - it is the fallback, i.e. the answer when no single
     *     band can contain the measured range: that is the widen signal Auto needs.
     */
    class TessitureEstimator
    {
    public:
        // Register indices, in the order of the plug-in's "voice_type" parameter.
        static constexpr int kUniversal = 0;

        /** Frequency ranges per register (Hz). This table IS the Voice Type table:
         *  PluginProcessor reads it from here, so a register cannot drift between the
         *  detector limits and what this estimator scores against. */
        static constexpr std::array<float, 6> kRegisterMinHz = { 30.0f,   82.41f,  110.0f,  130.81f, 174.61f, 261.63f };
        static constexpr std::array<float, 6> kRegisterMaxHz = { 1000.0f, 329.63f, 440.0f,  523.25f, 698.46f, 1046.50f };

        void reset()
        {
            haveData = false;
            voicedSec = 0.0f;
            lowOct = highOct = centreOct = 0.0f;
            stableCount = 0;
            lastBestIdx = -1;
        }

        /** Set the measurement memory depth in seconds: how long a stay inside the
         *  band keeps pulling the edges back toward the centre of the voice. */
        void setWindowSeconds (float s) noexcept { windowSec = juce::jmax (1.0f, s); }

        /** Feed one voiced detection. Only frames where the gate is open and YIN really
         *  found a pitch are fed - a fallback pitch from an unvoiced frame is not evidence.
         *  @param f0Hz       detected F0 in Hz (> 0; <= 0 is ignored, edges keep their state).
         *  @param strength   confidence of the measurement in [0,1] (1.0 = a clean detection).
         *  @param blockDurSec analysis duration this frame covers, in seconds. */
        void addDetection (float f0Hz, float strength, float blockDurSec) noexcept
        {
            if (f0Hz <= 0.0f || strength <= 0.0f || blockDurSec <= 0.0f)
                return; // unvoiced frame: no evidence, the edges keep their measured state

            const float dt = blockDurSec * juce::jmax (0.0f, juce::jmin (1.0f, strength));
            voicedSec += dt;

            const float x = std::log2 (f0Hz); // work in octaves: a register is two octaves wide

            if (! haveData)
            {
                lowOct = highOct = centreOct = x;
                haveData = true;
                return;
            }

            // Fast term for widening (outside the band), slow term for relaxing toward
            // the centre of the voice (inside it). See the class comment.
            const float aFast  = 1.0f - std::exp (-dt / kExpandSeconds);
            const float aSlow  = 1.0f - std::exp (-dt / windowSec);

            if (x < lowOct)       lowOct  -= aFast * (lowOct - x);   // leave the band -> widen fast
            else                  lowOct  += aSlow * (centreOct - lowOct);
            if (x > highOct)      highOct += aFast * (x - highOct);
            else                  highOct += aSlow * (centreOct - highOct);

            centreOct += aSlow * (x - centreOct);
        }

        /** The register that fits the measured tessitura right now, for the Suggest badge:
         *  -1 while there is not enough voiced evidence, or when no single band can contain
         *  it (then the honest answer is "stay on Universal", which says nothing to show).
         *  Does NOT require stability - a suggestion is allowed to move before Auto applies. */
        int peekSuggestion() const noexcept
        {
            if (! haveData || voicedSec < kMinVoicedSeconds)
                return -1;
            float s = 0.0f;
            const int idx = bestFit (s);
            return (idx >= 1 && s <= 1.0f) ? idx : -1;
        }

        /** Compute the apply-ready estimate. Returns true only when a stable, confident
         *  answer exists. outRegister is a voice_type index: 1..5 for a register that
         *  contains the measured range, kUniversal (0) when the voice has left every band
         *  and the applied range must be widened. */
        bool getEstimate (int& outRegister, float& outConfidence) noexcept
        {
            if (! haveData || voicedSec < kMinVoicedSeconds)
            {
                stableCount = 0;
                return false;
            }

            float bestScore = 1.0e9f;
            const int fitIdx = bestFit (bestScore);

            // score <= 1 means the band contains the measured edges within tolerance and
            // is not narrower than the span. Above 1, no register fits: widen to Universal.
            float conf = 0.0f;
            int idx = kUniversal;
            if (fitIdx >= 1 && bestScore <= 1.0f)
            {
                idx  = fitIdx;
                conf = 1.0f - bestScore; // the closer the voice sits inside the band, the more confident
            }
            else
            {
                idx  = kUniversal;
                conf = juce::jmin (1.0f, (bestScore - 1.0f) / kWidenGain); // how far out of every band the voice is
            }

            if (conf < kMinConfidence)
            {
                stableCount = 0;
                lastBestIdx = idx;
                return false;
            }

            if (idx == lastBestIdx)
                ++stableCount;
            else
            {
                stableCount = 0;
                lastBestIdx = idx;
            }

            // Hysteresis: the candidate must win kStableUpdates consecutive times, so a
            // short excursion outside the applied band cannot flip the register.
            if (stableCount < kStableUpdates)
                return false;

            outRegister = idx;
            outConfidence = conf;
            return true;
        }

        /** The measured edges in Hz, for tests and diagnostics (0 until there is data). */
        float measuredLowHz()  const noexcept { return haveData ? std::exp2 (lowOct)  : 0.0f; }
        float measuredHighHz() const noexcept { return haveData ? std::exp2 (highOct) : 0.0f; }

    private:
        static constexpr float kWindowSeconds     = 6.0f;   // measurement memory depth
        static constexpr float kExpandSeconds     = 1.2f;   // how fast an edge leaves the band outward
        static constexpr float kMaxShortfallOctaves = 0.30f; // octaves of voice tolerated outside a band
        static constexpr float kSpanAllowanceOctaves  = 0.45f; // extra span allowed over one band's width
        static constexpr float kWidenGain         = 0.5f;   // score above 1 -> widen confidence
        static constexpr float kMinConfidence     = 0.35f;  // require a clear fit before applying
        static constexpr int   kStableUpdates     = 10;     // ~10 consecutive wins at the live hop
        static constexpr float kMinVoicedSeconds  = 1.6f;   // voiced evidence needed before any opinion

        // Every narrow band is exactly two octaves wide (max / min = 4). Universal is not a
        // fit candidate: it has no edges to score, and applying it means "no register".
        static constexpr float kNarrowBandOctaves = 2.0f;

        bool haveData = false;
        float voicedSec = 0.0f;   // accumulated voiced analysis time (weighted by strength)
        float lowOct = 0.0f, highOct = 0.0f, centreOct = 0.0f; // log2(hz) domain
        float windowSec = kWindowSeconds;
        int stableCount = 0;
        int lastBestIdx = -1;

        /** Score every narrow register and return the best one. The score is the worst of
         *  "voice outside the band" / tolerance and "span over one band width" / allowance,
         *  so a band is disqualified by either rule; score <= 1 means it may be applied.
         *  outScore carries the winning score for the confidence formula.
         *  Tie rule: on equal score, the lowest band scanned wins. Every narrow band is two
         *  octaves wide, so bands that contain the voice all score zero and the choice is a
         *  convention: a higher register lifts the ceiling further above the singer's top,
         *  which buys no protection, so keeping the lowest band the voice still fits keeps
         *  the applied limits tight around the measured tessitura. */
        int bestFit (float& outScore) const noexcept
        {
            const float span = highOct - lowOct;
            const float overSpan = juce::jmax (0.0f, span - kNarrowBandOctaves);

            int   best = -1;
            float bestS = 1.0e9f;

            for (int r = 1; r < 6; ++r)
            {
                const float bandLo = std::log2 (kRegisterMinHz[static_cast<size_t> (r)]);
                const float bandHi = std::log2 (kRegisterMaxHz[static_cast<size_t> (r)]);

                // How far the voice falls outside this band on each side, in octaves.
                const float outside = juce::jmax (0.0f, bandLo - lowOct)
                                     + juce::jmax (0.0f, highOct - bandHi);
                const float s = juce::jmax (outside / kMaxShortfallOctaves, overSpan / kSpanAllowanceOctaves);

                if (s < bestS)
                {
                    best = r;
                    bestS = s;  // equal scores keep the band already scanned, i.e. the lower one
                }
            }

            outScore = bestS;
            return best;
        }
    };
} // namespace ovtdsp
