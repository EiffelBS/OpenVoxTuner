// tools/render_vibrato_ab.cpp
// OpenVoxTuner - offline A/B renderer for the vibrato-centre tracker fix
// Copyright (C) 2026 EiffelBS. Licensed under AGPLv3.
//
// The shifter A/B renderer does not include VibratoPreserver, so it cannot
// expose a change to the centre tracker. This tool renders ONE detection and
// correction trajectory through the shipped OLA shifter four times, changing
// only the centre-tracker policy and the preserve amount:
//
//   1. new centre (block-aware, note-jump guard), preserve = 1.00
//   2. legacy centre (fixed 0.2 coefficient, no jump guard), preserve = 1.00
//   3. new centre, preserve = 0.20 (current shipped default)
//   4. legacy centre, preserve = 0.20 (shipped default before the fix)
//
// Both centres receive f0 once per AUDIO BLOCK, which is what the processor
// does. The dry take is written alongside anonymised takes and a key file.
// Listen before reading key.txt.
//
// Usage:
//   render_vibrato_ab [--fast] [input.wav] [output-dir]
// --fast uses the Hard Tune detector (1536/256/median 1), which passes vibrato
// to the centre; the default uses the live detector (4096/2048/median 5).
// With no input, a synthetic detuned phrase with vibrato is used.

#include "../Source/dsp/PitchShifter.h"
#include "../Source/dsp/VibratoPreserver.h"
#include "../Source/dsp/YinPitchDetector.h"

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_formats/juce_audio_formats.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <random>
#include <string>
#include <vector>

namespace
{
    constexpr int    kBlock   = 256;
    constexpr double kRefRate = 44100.0;

    struct Detection
    {
        long long sample = 0;
        float f0 = 0.0f;
        float ratio = 1.0f;
    };

    std::vector<float> readWav (const juce::File& file, double& sampleRateOut)
    {
        juce::AudioFormatManager fm;
        fm.registerBasicFormats();
        std::unique_ptr<juce::AudioFormatReader> reader (fm.createReaderFor (file));
        if (reader == nullptr)
        {
            std::printf ("ERROR: cannot read '%s'\n", file.getFullPathName().toRawUTF8());
            return {};
        }
        sampleRateOut = reader->sampleRate;
        const int n = (int) reader->lengthInSamples;
        juce::AudioBuffer<float> buffer ((int) reader->numChannels, n);
        reader->read (&buffer, 0, n, 0, true, true);
        std::vector<float> mono ((size_t) n, 0.0f);
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            for (int i = 0; i < n; ++i)
                mono[(size_t) i] += buffer.getSample (ch, i) / (float) buffer.getNumChannels();
        return mono;
    }

    float quantiseToChromatic (float hz)
    {
        if (hz <= 0.0f) return 0.0f;
        const double midi = std::round (69.0 + 12.0 * std::log2 ((double) hz / 440.0));
        return (float) (440.0 * std::pow (2.0, (midi - 69.0) / 12.0));
    }

    // Mirrors the processor's live path: FIFO, 4x decimation, YIN, hop, then a
    // zero-order hold per audio block in renderVariant().
    std::vector<Detection> computeTrajectory (const std::vector<float>& x, double sr,
                                              float rangeMin, float rangeMax,
                                              int windowAt44, int hopAt44, int medianFrames)
    {
        const int window = juce::jmax (128, (int) std::lround ((double) windowAt44 * sr / kRefRate));
        const int hop    = juce::jmax (32,  (int) std::lround ((double) hopAt44 * sr / kRefRate));
        const int fifoSize = juce::jmax (4096, window * 2);
        const int decim = 4;
        const int decimWindow = juce::jmax (2, window / decim);

        // The range probe uses offline mode: the live octave heuristic can
        // report a held tone one octave low over a full analysis window.
        ovtdsp::YinPitchDetector probeDet;
        probeDet.prepare (sr / (double) decim, 512);
        probeDet.setFrequencyRange (30.0f, 1000.0f);
        probeDet.setOfflineMode (true);
        probeDet.setMedianFrames (1);
        const float probeHz = [&]() {
            std::vector<float> fifo ((size_t) fifoSize, 0.0f), linear ((size_t) decimWindow, 0.0f);
            std::vector<float> pitches;
            int w = 0, filled = 0, since = 0;
            for (size_t n = 0; n < x.size(); ++n)
            {
                fifo[(size_t) w] = x[n];
                w = (w + 1) % fifoSize;
                filled = juce::jmin (filled + 1, fifoSize);
                if (++since < hop || filled < window) continue;
                since = 0;
                int idx = (w - window + fifoSize) % fifoSize;
                for (int d = 0; d < decimWindow; ++d)
                {
                    float sum = 0.0f;
                    for (int k = 0; k < decim; ++k) { sum += fifo[(size_t) idx]; idx = (idx + 1) % fifoSize; }
                    linear[(size_t) d] = sum / (float) decim;
                }
                const float f = probeDet.detectPitch (linear.data(), decimWindow);
                if (f > 0.0f) pitches.push_back (f);
            }
            if (pitches.empty()) return 0.0f;
            std::sort (pitches.begin(), pitches.end());
            return pitches[pitches.size() / 2];
        }();

        if (probeHz > 0.0f)
        {
            rangeMin = juce::jmax (40.0f, probeHz * 0.6f);
            rangeMax = juce::jmin (2000.0f, probeHz * 1.8f);
        }

        ovtdsp::YinPitchDetector det;
        det.prepare (sr / (double) decim, 512);
        det.setFrequencyRange (rangeMin, rangeMax);
        det.setMedianFrames (medianFrames);

        std::vector<float> fifo ((size_t) fifoSize, 0.0f), linear ((size_t) decimWindow, 0.0f);
        int w = 0, filled = 0, since = 0;
        std::vector<Detection> traj;
        traj.reserve (x.size() / (size_t) hop + 4);

        for (size_t n = 0; n < x.size(); ++n)
        {
            fifo[(size_t) w] = x[n];
            w = (w + 1) % fifoSize;
            filled = juce::jmin (filled + 1, fifoSize);
            if (++since < hop || filled < window) continue;
            since = 0;
            int idx = (w - window + fifoSize) % fifoSize;
            for (int d = 0; d < decimWindow; ++d)
            {
                float sum = 0.0f;
                for (int k = 0; k < decim; ++k) { sum += fifo[(size_t) idx]; idx = (idx + 1) % fifoSize; }
                linear[(size_t) d] = sum / (float) decim;
            }
            const float f = det.detectPitch (linear.data(), decimWindow);
            if (f <= 0.0f) continue;
            const float target = quantiseToChromatic (f);
            traj.push_back ({ (long long) n, f,
                              (target > 0.0f) ? juce::jlimit (0.25f, 4.0f, target / f) : 1.0f });
        }
        std::printf ("detector: %d/%d/median %d at %.0f Hz; probe %.1f Hz; range %.0f..%.0f; %d detections\n",
                     windowAt44, hopAt44, medianFrames, sr, probeHz, rangeMin, rangeMax, (int) traj.size());
        return traj;
    }

    // Exact behaviour of the centre tracker before the block-aware fix.
    struct LegacyCentre
    {
        float center = 0.0f;
        void update (float f0)
        {
            if (f0 <= 0.0f) return;
            if (center <= 0.0f) center = f0;
            else center += 0.2f * (f0 - center);
        }
    };

    struct Variant
    {
        std::string label;
        bool legacy = false;
        float preserve = 1.0f;
        std::vector<float> out;
        double pitchDepth = 0.0;
    };

    void renderVariant (Variant& v, const std::vector<float>& in,
                        const std::vector<Detection>& traj, double sr)
    {
        std::vector<float> out (in.size(), 0.0f);
        size_t detIdx = 0;
        float currentF0 = 0.0f, currentRatio = 1.0f;

        ovtdsp::PitchShifter shifter;
        shifter.prepare (sr, kBlock);
        shifter.setAttackTimeMs (30.0f);
        shifter.setLatencyMs (10.0f);
        shifter.setRatioJumpEnvelopeEnabled (false);

        ovtdsp::VibratoPreserver newCentre;
        newCentre.prepare (sr, kBlock);
        LegacyCentre oldCentre;

        juce::AudioBuffer<float> inBuf (1, kBlock), outBuf (1, kBlock);
        std::vector<double> deviations;

        for (size_t pos = 0; pos < in.size(); pos += kBlock)
        {
            const int n = (int) std::min<size_t> ((size_t) kBlock, in.size() - pos);
            while (detIdx < traj.size() && traj[detIdx].sample <= (long long) pos)
            {
                currentF0 = traj[detIdx].f0;
                currentRatio = traj[detIdx].ratio;
                ++detIdx;
            }

            float ratio = currentRatio;
            if (currentF0 > 0.0f)
            {
                if (v.legacy)
                {
                    oldCentre.update (currentF0);
                    const float targetCentre = quantiseToChromatic (oldCentre.center);
                    const float ratioCentre = oldCentre.center > 0.0f ? targetCentre / oldCentre.center : 1.0f;
                    ratio = currentRatio * (1.0f - v.preserve) + ratioCentre * v.preserve;
                }
                else
                {
                    newCentre.update (currentF0);
                    const float targetCentre = quantiseToChromatic (newCentre.getCenter());
                    ratio = newCentre.blend (currentRatio, currentF0, targetCentre, v.preserve);
                }

                if ((double) pos / sr > 0.5)
                {
                    const double sung = currentF0 * ratio;
                    const double target = quantiseToChromatic (currentF0);
                    if (sung > 0.0 && target > 0.0)
                        deviations.push_back (std::abs (1200.0 * std::log2 (sung / target)));
                }
            }

            inBuf.clear();
            outBuf.clear();
            inBuf.copyFrom (0, 0, in.data() + pos, n);
            shifter.process (inBuf, outBuf, ratio, 1.0f, currentF0);
            std::memcpy (out.data() + pos, outBuf.getReadPointer (0), (size_t) n * sizeof (float));
        }
        v.out = std::move (out);
        double sum = 0.0;
        for (double d : deviations) sum += d;
        v.pitchDepth = deviations.empty() ? 0.0 : sum / (double) deviations.size();
    }

    double rmsOf (const std::vector<float>& v, size_t from)
    {
        double sum = 0.0;
        for (size_t i = from; i < v.size(); ++i) sum += (double) v[i] * v[i];
        return std::sqrt (sum / (double) juce::jmax<size_t> (1, v.size() - from));
    }

    bool writeWav (const juce::File& file, const std::vector<float>& samples, double sr)
    {
        file.deleteFile();
        std::unique_ptr<juce::OutputStream> stream (file.createOutputStream());
        if (stream == nullptr) return false;
        juce::WavAudioFormat wav;
        auto options = juce::AudioFormatWriterOptions{}
                           .withSampleRate (sr)
                           .withNumChannels (1)
                           .withBitsPerSample (24)
                           .withSampleFormat (juce::AudioFormatWriterOptions::SampleFormat::integral);
        auto writer = wav.createWriterFor (stream, options);
        if (writer == nullptr) return false;
        juce::AudioBuffer<float> buffer (1, (int) samples.size());
        buffer.copyFrom (0, 0, samples.data(), (int) samples.size());
        const bool ok = writer->writeFromAudioSampleBuffer (buffer, 0, buffer.getNumSamples());
        writer.reset();
        return ok;
    }
}

int main (int argc, char* argv[])
{
    std::printf ("OpenVoxTuner - vibrato-centre A/B renderer\n");

    int argIndex = 1;
    bool fast = false;
    if (argc > argIndex && std::strcmp (argv[argIndex], "--fast") == 0)
    {
        fast = true;
        ++argIndex;
    }
    // The live path uses a 5-frame median at a 46 ms hop, which already removes
    // most vibrato before the centre sees it. Hard Tune runs 1536/256/median 1,
    // so the detector passes the LFO through: that is where the centre matters.
    const int windowAt44 = fast ? 1536 : 4096;
    const int hopAt44    = fast ? 256  : 2048;
    const int medianFrames = fast ? 1 : 5;

    const juce::File outputDir = (argc > argIndex + 1)
        ? juce::File::getCurrentWorkingDirectory().getChildFile (argv[argIndex + 1])
        : juce::File::getCurrentWorkingDirectory().getChildFile (
              fast ? "build/ab_vibrato_centre_fast" : "build/ab_vibrato_centre");
    outputDir.createDirectory();

    std::vector<float> input;
    double sr = kRefRate;
    if (argc > argIndex)
    {
        const juce::File inFile = juce::File::getCurrentWorkingDirectory().getChildFile (argv[argIndex]);
        input = readWav (inFile, sr);
        if (input.empty()) return 1;
        std::printf ("input: %s (%.2f s, %.0f Hz, mono downmix)\n",
                     inFile.getFileName().toRawUTF8(), (double) input.size() / sr, sr);
    }
    else
    {
        // Out-of-tune by design: a tune-perfect take makes a tuner inaudible.
        const double notes[] = { 220.0, 261.63, 329.63 };
        const double detune[] = { 38.0, -42.0, 27.0 };
        const int n = (int) std::llround (4.0 * sr);
        input.assign ((size_t) n, 0.0f);
        for (int k = 0; k < 3; ++k)
        {
            const double start = 0.2 + k * 1.15;
            const double f0 = notes[k] * std::pow (2.0, detune[k] / 1200.0);
            double phase = 0.0;
            for (int i = 0; i < (int) (1.0 * sr) && start * sr + i < n; ++i)
            {
                const double t = i / sr;
                const double env = std::min ({ 1.0, t / 0.03, (1.0 - t) / 0.05 });
                const double vib = (t > 0.2) ? 40.0 * std::sin (2.0 * 3.141592653589793 * 5.0 * (t - 0.2)) : 0.0;
                phase += 2.0 * 3.141592653589793 * f0 * std::pow (2.0, vib / 1200.0) / sr;
                const float s = (float) (0.45 * juce::jmax (0.0, env)
                                         * (0.60 * std::sin (phase) + 0.28 * std::sin (2.0 * phase)
                                            + 0.12 * std::sin (3.0 * phase)));
                input[(size_t) (start * sr) + (size_t) i] += s;
            }
        }
        std::printf ("input: synthetic detuned phrase with 5 Hz / 40 cent vibrato (%.2f s, %.0f Hz)\n",
                     (double) input.size() / sr, sr);
    }

    const auto traj = computeTrajectory (input, sr, 30.0f, 1000.0f,
                                         windowAt44, hopAt44, medianFrames);
    if (traj.empty())
    {
        std::printf ("ERROR: no voiced pitch detected.\n");
        return 1;
    }

    std::vector<Variant> variants;
    variants.push_back ({ "NEW centre, preserve 100%", false, 1.0f, {}, 0.0 });
    variants.push_back ({ "LEGACY centre, preserve 100%", true, 1.0f, {}, 0.0 });
    variants.push_back ({ "NEW centre, preserve 20% (current default)", false, 0.20f, {}, 0.0 });
    variants.push_back ({ "LEGACY centre, preserve 20% (previous default)", true, 0.20f, {}, 0.0 });

    const double dryRms = rmsOf (input, (size_t) (0.1 * sr));
    for (auto& v : variants)
    {
        renderVariant (v, input, traj, sr);
        const double outRms = rmsOf (v.out, (size_t) (0.1 * sr));
        double gain = (outRms > 1.0e-9) ? dryRms / outRms : 1.0;
        float peak = 0.0f;
        for (auto s : v.out) peak = juce::jmax (peak, std::abs (s));
        if (peak * (float) gain > 0.89f) gain = 0.89 / (double) peak;
        for (auto& s : v.out) s = (float) (s * gain);
        std::printf ("  rendered %-50s mean |deviation from target| %.1f c, gain %+5.1f dB\n",
                     v.label.c_str(), v.pitchDepth, 20.0 * std::log10 (juce::jmax (1.0e-9, gain)));
    }

    std::vector<int> order { 0, 1, 2, 3 };
    std::shuffle (order.begin(), order.end(), std::mt19937 (20261122));
    writeWav (outputDir.getChildFile ("dry.wav"), input, sr);
    for (int i = 0; i < (int) order.size(); ++i)
    {
        const juce::String name = "take_" + juce::String (i + 1).paddedLeft ('0', 2) + ".wav";
        writeWav (outputDir.getChildFile (name), variants[(size_t) order[(size_t) i]].out, sr);
    }
    juce::String key;
    for (int i = 0; i < (int) order.size(); ++i)
        key += "take_" + juce::String (i + 1).paddedLeft ('0', 2) + " = "
             + variants[(size_t) order[(size_t) i]].label.c_str() + "\n";
    outputDir.getChildFile ("key.txt").replaceWithText (key);

    std::printf ("\nwrote %s\nlisten to dry.wav then take_01..take_04 BEFORE reading key.txt.\n",
                 outputDir.getFullPathName().toRawUTF8());
    return 0;
}
