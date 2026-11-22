// VibratoPreserver.h
// OpenVoxTuner DSP module
// Copyright (C) 2026 EiffelBS. Licensed under AGPLv3.



#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <cmath>

namespace ovtdsp
{
    class VibratoPreserver
    {
    public:
        VibratoPreserver() noexcept { prepare (44100.0, 2048); }

        // Time constant of the centre tracker. 200 ms removes typical 4-8 Hz
        // vibrato; the note-jump guard below keeps real note changes fast.
        static constexpr float kCenterTauSeconds = 0.20f;

        // A single update differing by more than one semitone is a new note,
        // not vibrato. Between consecutive 5 Hz updates a 512-sample block at
        // 44.1 kHz spans about 18 cents, far below this threshold, so an LFO
        // never triggers the guard.
        static constexpr float kNoteJumpCents = 100.0f;

        /** Set the tracker coefficient for the actual call rate. update() is
         *  called once per AUDIO BLOCK, not once per detector window: with a
         *  fixed coefficient the effective time constant changes with the DAW
         *  buffer size (12 ms at 128 samples against 208 ms at 2048). */
        void prepare (double sampleRate, int blockSize) noexcept
        {
            const double dt = static_cast<double> (blockSize) / sampleRate;
            alpha = static_cast<float> (1.0 - std::exp (-dt / static_cast<double> (kCenterTauSeconds)));
        }

        /** Feed a newly detected pitch into the center tracker.
         *  @param f0 detected instantaneous pitch in Hz. Pass <= 0 for silence
         *           (the center is held so re-attacks do not jump). */
        void update (float f0)
        {
            if (f0 <= 0.0f)
                return;                 // silence: keep the last center
            if (center <= 0.0f)
            {
                center = f0;            // initialise on a fresh attack
                return;
            }
            const float jumpCents = 1200.0f * std::log2 (f0 / center);
            if (std::abs (jumpCents) >= kNoteJumpCents)
            {
                center = f0;            // new note: do not drag the old centre along
                return;
            }
            center += alpha * (f0 - center);
        }

        /** Reset the tracked center (e.g. on transport seek / preset load). */
        void reset() noexcept { center = 0.0f; }

        /** Current smoothed center pitch (Hz). */
        float getCenter() const noexcept { return center; }

        /** Blend the instantaneous autotune ratio toward the vibrato-preserving
         *  (center-based) ratio.
         *
         *  @param targetRatioInstant ratio_full = quantize(f0) / f0
         *  @param f0                  instantaneous pitch (Hz)
         *  @param targetCenter        quantize(center) in auto mode, or the
         *                             curve target evaluated at the center pitch
         *  @param preserve            blend amount, 0..1 (0 = off / classic,
         *                             1 = full vibrato preservation)
         *  @return blended ratio. At preserve == 0 this is targetRatioInstant;
         *          at preserve == 1 it is targetCenter / center, which keeps the
         *          f0 * ratio modulation intact so the vibrato survives.
         */
        float blend (float targetRatioInstant, float f0, float targetCenter,
                     float preserve) const noexcept
        {
            if (preserve <= 0.0f || center <= 0.0f || f0 <= 0.0f)
                return targetRatioInstant;
            const float ratioCenter = targetCenter / center;
            return targetRatioInstant * (1.0f - preserve) + ratioCenter * preserve;
        }

    private:
        float center = 0.0f;
        float alpha  = 0.2f; // see prepare(); the ctor sets the 44.1 kHz / 2048 default
    };
}



