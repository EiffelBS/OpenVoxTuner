#pragma once
// VibratoTest.cpp
// Unit test
// Copyright (C) 2026 EiffelBS. Licensed under AGPLv3.



#include <juce_audio_processors/juce_audio_processors.h>
#include <algorithm>
#include <cmath>
#include <vector>
#include "../../Source/dsp/VibratoPreserver.h"

class VibratoPreserverTest : public juce::UnitTest
{
public:
    VibratoPreserverTest() : juce::UnitTest ("VibratoPreserver") {}

    void runTest() override
    {
        // --- Center tracking on a steady pitch ------------------------------
        beginTest ("Center tracker converges to a steady pitch");
        {
            ovtdsp::VibratoPreserver vp;
            for (int i = 0; i < 50; ++i)
                vp.update (220.0f);
            expectWithinAbsoluteError (vp.getCenter(), 220.0f, 1.0e-3f,
                                       "center should equal the steady pitch");
        }

        // --- Silence holds the last center, no jump ------------------------
        beginTest ("Silence holds the center (re-attack does not jump)");
        {
            ovtdsp::VibratoPreserver vp;
            for (int i = 0; i < 20; ++i)
                vp.update (330.0f);
            for (int i = 0; i < 10; ++i)
                vp.update (0.0f); // silence
            expectWithinAbsoluteError (vp.getCenter(), 330.0f, 1.0e-3f,
                                       "center must hold during silence");
        }

        // --- reset() clears the center -------------------------------------
        beginTest ("reset() clears the tracked center");
        {
            ovtdsp::VibratoPreserver vp;
            for (int i = 0; i < 20; ++i)
                vp.update (440.0f);
            vp.reset();
            expect (vp.getCenter() <= 0.0f, "center should be cleared after reset");
        }

        // --- Small drift is smoothed, a real note change re-centres ------
        beginTest ("Low-pass smooths small pitch drift, jumps to a new note");
        {
            ovtdsp::VibratoPreserver vp;
            for (int i = 0; i < 50; ++i)
                vp.update (220.0f);

            // A sub-semitone drift stays in the low-pass path: no jump.
            vp.update (226.0f);
            const float afterOne = vp.getCenter();
            expect (afterOne > 220.0f, "center should start rising");
            expect (afterOne < 226.0f, "a small drift must not jump in one block");
            for (int i = 0; i < 200; ++i)
                vp.update (226.0f);
            expectWithinAbsoluteError (vp.getCenter(), 226.0f, 1.0e-2f,
                                       "center should converge to the drifted pitch");

            // A one-octave step is a new note: the slow 200 ms centre must
            // snap to it, otherwise the correction targets the old note.
            vp.update (440.0f);
            expectWithinAbsoluteError (vp.getCenter(), 440.0f, 1.0e-3f,
                                       "a note jump must re-centre in one block");
        }

        // --- blend: preserve == 0 keeps the instantaneous ratio -----------
        beginTest ("blend(preserve=0) returns the instantaneous ratio");
        {
            ovtdsp::VibratoPreserver vp;
            for (int i = 0; i < 50; ++i)
                vp.update (220.0f);
            const float instant = 1.5f; // arbitrary instantaneous ratio
            const float centerRatio = vp.blend (instant, 220.0f, 242.0f, 0.0f);
            expectWithinAbsoluteError (centerRatio, instant, 1.0e-6f,
                                       "preserve=0 must pass through instant ratio");
        }

        // --- blend: preserve == 1 uses the center-based ratio -------------
        beginTest ("blend(preserve=1) uses the constant center ratio");
        {
            ovtdsp::VibratoPreserver vp;
            for (int i = 0; i < 50; ++i)
                vp.update (220.0f);
            const float targetCenter = 242.0f;        // ratioCenter = 1.1
            const float ratioC = vp.blend (1.0f, 220.0f, targetCenter, 1.0f);
            expectWithinAbsoluteError (ratioC, 1.1f, 1.0e-5f,
                                       "preserve=1 must return targetCenter/center");
        }

        // --- Core contract: vibrato is preserved at preserve=1 ------------
        // Classic correction (preserve=0) snaps every instantaneous pitch to
        // the target, flattening the vibrato. The center-based correction
        // (preserve=1) re-applies a constant ratio to f0, so the modulation
        // around the center survives.
        beginTest ("Vibrato modulation survives at preserve=1 (destroyed at 0)");
        {
            ovtdsp::VibratoPreserver vp;
            const float centerHz = 220.0f;
            for (int i = 0; i < 50; ++i)
                vp.update (centerHz);
            const float targetCenter = centerHz * 1.1f; // ratioCenter = 1.1

            // Vibrato: +/- 50 cents around the center pitch.
            const float f0Low  = centerHz * std::pow (2.0f, -50.0f / 1200.0f);
            const float f0High = centerHz * std::pow (2.0f,  50.0f / 1200.0f);

            // Instantaneous "snap to target" ratio for each f0.
            const float instantLow  = targetCenter / f0Low;
            const float instantHigh = targetCenter / f0High;

            // Classic path: output is always the target (flat).
            const float outLowClassic  = f0Low  * vp.blend (instantLow,  f0Low,  targetCenter, 0.0f);
            const float outHighClassic = f0High * vp.blend (instantHigh, f0High, targetCenter, 0.0f);
            expectWithinAbsoluteError (outLowClassic,  targetCenter, 1.0e-3f, "classic: low f0 snapped to target");
            expectWithinAbsoluteError (outHighClassic, targetCenter, 1.0e-3f, "classic: high f0 snapped to target");
            expectWithinAbsoluteError (outLowClassic, outHighClassic, 1.0e-4f,
                                       "classic path destroys the vibrato (flat output)");

            // Vibrato path: output scaled by constant ratioCenter = 1.1.
            const float outLowVib  = f0Low  * vp.blend (instantLow,  f0Low,  targetCenter, 1.0f);
            const float outHighVib = f0High * vp.blend (instantHigh, f0High, targetCenter, 1.0f);
            expectWithinAbsoluteError (outLowVib,  f0Low  * 1.1f, 1.0e-3f, "vibrato: low output = f0*1.1");
            expectWithinAbsoluteError (outHighVib, f0High * 1.1f, 1.0e-3f, "vibrato: high output = f0*1.1");
            // The output modulation (Low<->High) must mirror the input modulation.
            const float inMod  = f0High - f0Low;
            const float outMod = outHighVib - outLowVib;
            expectWithinAbsoluteError (outMod, inMod * 1.1f, 1.0e-2f,
                                       "vibrato: output modulation tracks input * ratioCenter");
            expect (std::abs (outMod) > 1.0e-2f,
                    "vibrato path must retain a non-zero modulation");
        }

        // --- Live call rate: the centre must ignore the vibrato LFO -----------
        // The production call site feeds update() once per AUDIO BLOCK
        // (PluginProcessor.cpp:2112, reached from processBlock at 3190), not
        // once per 2048-sample detector window. VibratoPreserver documents a
        // ~200 ms centre, which is only true at a 2048-sample block rate.
        // This test replays the real call rate at three DAW buffer sizes and
        // measures whether the centre still removes a 5 Hz / +/-50 cents LFO.
        // The singer is already on pitch (target == base), so at preserve == 1
        // the corrected pitch must be the input pitch, modulation included.
        beginTest ("Vibrato centre ignores the LFO at real block rates");
        {
            struct Metrics
            {
                double inputDepth = 0.0;
                double outputDepth = 0.0;
                double centerDepth = 0.0;
            };

            const auto depthOf = [] (const std::vector<double>& values) {
                if (values.size() < 8)
                    return 0.0;
                auto sorted = values;
                std::sort (sorted.begin(), sorted.end());
                const size_t lo = sorted.size() / 40;               // 2.5th percentile
                const size_t hi = sorted.size() - 1 - sorted.size() / 40;
                return 0.5 * (sorted[hi] - sorted[lo]);             // half-range
            };

            const auto measure = [&] (int blockSize, double sampleRate) {
                const double blockSec = static_cast<double> (blockSize) / sampleRate;
                const int blocks = static_cast<int> (std::lround (4.0 / blockSec));
                const double baseHz = 220.0;
                const double depthCents = 50.0;
                const double vibratoHz = 5.0;

                ovtdsp::VibratoPreserver vp;
                vp.prepare (sampleRate, blockSize);
                std::vector<double> inCents, outCents, centerCents;
                for (int b = 0; b < blocks; ++b)
                {
                    const double t = b * blockSec;
                    const double phase = 2.0 * juce::MathConstants<double>::pi * vibratoHz * t;
                    const double f0 = baseHz * std::pow (2.0, depthCents * std::sin (phase) / 1200.0);
                    vp.update (static_cast<float> (f0));

                    // In-tune case: targetRatioInstant == 1, targetCenter == 220,
                    // so preserve == 1 must return 220 / center.
                    const double ratio = vp.blend (baseHz / f0, static_cast<float> (f0),
                                                   static_cast<float> (baseHz), 1.0f);
                    const double center = vp.getCenter();
                    if (t > 1.0 && center > 0.0)
                    {
                        inCents.push_back (1200.0 * std::log2 (f0 / baseHz));
                        outCents.push_back (1200.0 * std::log2 ((f0 * ratio) / baseHz));
                        centerCents.push_back (1200.0 * std::log2 (center / baseHz));
                    }
                }
                return Metrics { depthOf (inCents), depthOf (outCents), depthOf (centerCents) };
            };

            double worstPreservation = 1.0;
            double bestPreservation = 0.0;
            for (int blockSize : { 128, 256, 512 })
            {
                const auto m = measure (blockSize, 44100.0);
                const double preservation = m.inputDepth > 0.0 ? m.outputDepth / m.inputDepth : 0.0;
                worstPreservation = std::min (worstPreservation, preservation);
                bestPreservation = std::max (bestPreservation, preservation);

                logMessage ("block " + juce::String (blockSize) +
                            ": input " + juce::String (m.inputDepth, 2) +
                            " c, output " + juce::String (m.outputDepth, 2) +
                            " c, centre " + juce::String (m.centerDepth, 2) +
                            " c, preservation " + juce::String (preservation, 3));

                expectWithinAbsoluteError (m.inputDepth, 50.0, 3.0,
                                           "measurement: the input vibrato must be +/-50 cents");
                expect (m.centerDepth < 10.0,
                        "the centre must remove a 5 Hz vibrato (documented ~200 ms time constant)");
                expect (preservation > 0.8,
                        "preserve == 1 must keep the vibrato in the corrected pitch");
            }
            expect (bestPreservation - worstPreservation < 0.1,
                    "preservation must not depend on the DAW buffer size");
        }
    }
};

static VibratoPreserverTest vibratoPreserverTest;


