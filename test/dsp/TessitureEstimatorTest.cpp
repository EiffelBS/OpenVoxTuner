#pragma once
// TessitureEstimatorTest.cpp
// Unit test
// Copyright (C) 2026 EiffelBS. Licensed under AGPLv3.



#include <juce_audio_processors/juce_audio_processors.h>
#include "../../Source/dsp/TessitureEstimator.h"

namespace
{
    using Tess = ovtdsp::TessitureEstimator;

    // Live analysis hop: the plug-in detects on a 46 ms hop, so every frame in these tests is one
    // analysis of that length - exactly what the estimator sees in a DAW.
    constexpr float kHopDur = 0.046f;

    /** Feed `blocks` frames cycling over `notes`, calling getEstimate() every frame like the real-time
      * plug-in does, and collect the registers ACCEPTED for apply. `recorded` carries the register the
      * caller already has applied from phase to phase, because an accepted register stays accepted on
      * every later hop: the estimator sees no reason to re-apply it, and the plug-in answers that by
      * comparing against the live parameter, so nothing is written twice. Recording changes only is what
      * makes "one voice_type applied once" a testable claim. */
    void feedAndCollect (Tess& est, const float* notes, int noteCount, int blocks,
                         std::vector<int>& applied, int& recorded)
    {
        for (int block = 0; block < blocks; ++block)
        {
            est.addDetection (notes[block % noteCount], 1.0f, kHopDur);

            int reg = -1; float conf = 0.0f;
            if (est.getEstimate (reg, conf) && reg != recorded)
            {
                recorded = reg;
                applied.push_back (reg);
            }
        }
    }
}

class TessitureEstimatorTest : public juce::UnitTest
{
public:
    TessitureEstimatorTest() : juce::UnitTest ("TessitureEstimator") {}

    void runTest() override
    {
        // Register indices, the order of the plug-in's voice_type parameter.
        const int Universal = 0, Bass = 1, Baritone = 2, Tenor = 3, Alto = 4, Soprano = 5;
        const int kStableUpdates = 10; // hysteresis: a candidate must win this many times in a row

        beginTest ("Silence yields no estimate");
        {
            Tess est;
            for (int i = 0; i < 200; ++i)
                est.addDetection (0.0f, 0.0f, kHopDur); // unvoiced frames: gate closed / YIN found nothing

            int reg = -1; float conf = 0.0f;
            expect (! est.getEstimate (reg, conf), "unvoiced frames must not produce an estimate");
            expectEquals (est.peekSuggestion(), -1, "no suggestion while there is no voiced evidence");
            expectEquals (est.measuredLowHz(),  0.0f, "no measurement yet: low edge stays unset");
            expectEquals (est.measuredHighHz(), 0.0f, "no measurement yet: high edge stays unset");
        }

        beginTest ("A stable bass-baritone voice applies one register once");
        {
            Tess est;
            // A mid-low voice singing between 120 Hz and 270 Hz. Its smoothed edges settle around
            // 143-231 Hz, inside Bass (82-330). Baritone also contains that measurement and scores the
            // same zero out-of-range time, so the documented rule decides: on equal score the lowest band
            // wins, which keeps the applied limits tight around the voice instead of lifting them up.
            const float notes[] = { 120.0f, 150.0f, 190.0f, 230.0f, 270.0f };
            int recorded = -1;
            std::vector<int> applied;
            feedAndCollect (est, notes, 5, 400, applied, recorded);

            expect (! applied.empty(), "a stable tessitura must converge to one register");
            expectEquals (static_cast<int> (applied.size()), 1, "one converged voice_type is applied once, not repeatedly");
            expectEquals (applied[0], Bass, "the lowest band containing the measured edges wins the equal score");

            // The edges are quantiles of the voice, not its extremes: they stay inside the sung span, so a
            // single fry note cannot widen them to the whole measured range.
            const float low = est.measuredLowHz(), high = est.measuredHighHz();
            expect (low > 105.0f && low < 240.0f, "the low edge tracks the bulk of the voice");
            expect (high > 170.0f && high < 330.0f, "the high edge tracks the bulk of the voice");

            // The applied band contains them, which is what keeps the voice inside its limits.
            expect (low >= Tess::kRegisterMinHz[Bass] * 0.98f, "the applied band holds the measured low edge");
            expect (high <= Tess::kRegisterMaxHz[Bass], "the applied band holds the measured high edge");
        }

        beginTest ("A rising tessitura walks the register up one band at a time");
        {
            Tess est;
            const float baritone[] = { 120.0f, 150.0f, 190.0f, 230.0f, 270.0f };
            int recorded = -1;
            std::vector<int> phase1;
            feedAndCollect (est, baritone, 5, 400, phase1, recorded);
            expectEquals (phase1.size() == 1 ? phase1[0] : -1, Bass, "the low voice applies the lowest band containing it");

            // The singer moves up into a tenor tessitura. The smoothed high edge passes Baritone's ceiling
            // first, which is what makes Tenor the lowest band that contains the measurement; the switch
            // must not happen on the first frame favouring Tenor - hysteresis has to see the candidate win
            // kStableUpdates consecutive times before Auto is allowed to apply it.
            const float tenor[] = { 280.0f, 340.0f, 420.0f, 500.0f };
            std::vector<int> phase2;
            int blockAtTenor = -1;
            for (int block = 0; block < 600; ++block)
            {
                est.addDetection (tenor[block % 4], 1.0f, kHopDur);
                int reg = -1; float conf = 0.0f;
                if (est.getEstimate (reg, conf) && reg != recorded)
                {
                    recorded = reg;
                    phase2.push_back (reg);
                    if (reg == Tenor)
                        blockAtTenor = block;
                }
            }

            expectEquals (static_cast<int> (phase2.size()), 2, "the register moves up through Baritone on its way to Tenor");
            expectEquals (phase2[0], Baritone, "Baritone is the next band that contains the rising measurement");
            expectEquals (phase2[1], Tenor, "the tenor tessitura ends on Tenor");

            expect (blockAtTenor >= kStableUpdates, "a switch waits for the candidate to win kStableUpdates times in a row");

            // The ladder is monotone: bands only move up as the voice rises, so a register can never be
            // tightened onto the singer on the way.
            expect (phase1[0] < phase2[0] && phase2[0] < phase2[1], "the register ladder never steps down");

            const float low = est.measuredLowHz(), high = est.measuredHighHz();
            expect (low >= Tess::kRegisterMinHz[Tenor] * 0.98f, "Tenor's floor holds the measured low edge");
            expect (high <= Tess::kRegisterMaxHz[Tenor] * 1.02f, "Tenor's ceiling holds the measured high edge");
        }

        beginTest ("A span crossing registers applies the lowest band that contains it");
        {
            Tess est;
            // A voice singing from ~180 Hz to ~520 Hz: Baritone cannot hold the sung top (its ceiling is
            // 440 Hz), Tenor and Alto both can. The smoothed edges end near 222-432 Hz, which Baritone does
            // contain, so the documented rule answers Baritone. Bass loses the high edge first, which is why
            // the path to that answer (Bass, then Baritone) is deterministic instead of flipping between two
            // valid registers on every hop.
            const float notes[] = { 180.0f, 300.0f, 420.0f, 520.0f };
            int recorded = -1;
            std::vector<int> applied;
            feedAndCollect (est, notes, 4, 400, applied, recorded);

            expectEquals (static_cast<int> (applied.size()), 2, "the estimate settles once the edges stop moving");
            expectEquals (applied[0], Bass, "the first accepted band is the lowest containing the early measurement");
            expectEquals (applied[1], Baritone, "Baritone takes over when the high edge passes Bass's ceiling");

            const float low = est.measuredLowHz(), high = est.measuredHighHz();
            expect (high > Tess::kRegisterMinHz[Tenor] * 0.9f && high < Tess::kRegisterMaxHz[Baritone],
                    "the smoothed top edge lands inside Baritone, below its ceiling");
            expect (low >= Tess::kRegisterMinHz[Baritone] * 0.98f && high <= Tess::kRegisterMaxHz[Baritone] * 1.02f,
                    "the applied register contains the measured tessitura");
        }

        beginTest ("Auto measures wide, applies narrow, widens when the singer leaves every band");
        {
            Tess est;
            int recorded = -1;

            // Phase 1: a low voice - apply a narrow band that contains it.
            const float lowVoice[] = { 100.0f, 130.0f, 160.0f, 200.0f };
            std::vector<int> phase1;
            feedAndCollect (est, lowVoice, 4, 400, phase1, recorded);
            expect (! phase1.empty(), "the low voice gets a register applied");
            const int narrow = phase1.back();
            expect (narrow >= Bass && narrow <= Baritone, "a low voice applies one of the low registers");

            // Phase 2: the singer uses extremes far outside any single band (a fry near ~45 Hz and a bright
            // belt near ~900 Hz). The measured span then exceeds every narrow band, so Auto must widen to
            // Universal and never squeeze a narrower band onto this voice.
            const float wide[] = { 45.0f, 900.0f };
            std::vector<int> phase2;
            feedAndCollect (est, wide, 2, 600, phase2, recorded);

            expect (! phase2.empty(), "the wide measurement reports a widen to Universal");
            for (int r : phase2)
                expectEquals (r, Universal, "no band narrower than the measured span is ever applied");

            // One read of the current state, not a loop: calling getEstimate() without feeding frames would
            // keep counting stability on evidence that never arrived.
            int reg = -1; float conf = 0.0f;
            const bool widenedToUniversal = est.getEstimate (reg, conf);
            expect (widenedToUniversal, "leaving every band widens the applied register");
            expectEquals (reg, Universal, "the widening answer is Universal, the fallback range");
            expect (conf >= 0.35f, "the widen signal is confident enough for Auto to act on it");

            // The quantiles must genuinely cover more than one two-octave band, so a narrow register is
            // disqualified by measurement rather than by assumption.
            expect (est.measuredLowHz() < Tess::kRegisterMinHz[Bass], "the measured low edge left Bass's floor");
            expect (est.measuredHighHz() > est.measuredLowHz() * 4.4f, "the measured span is wider than any narrow band");
        }
    }
};

static TessitureEstimatorTest tessitureEstimatorTest;
