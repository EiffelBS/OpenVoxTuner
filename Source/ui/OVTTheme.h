// OVTTheme.h
// OpenVoxTuner DSP module
// Copyright (C) 2026 EiffelBS. Licensed under AGPLv3.


// Theme state and the shared colour palette migrated to the eiffelbs-ui
// design system (ebs:: namespace). This header keeps ONLY the app-specific
// waveform overlay renderer, which depends on juce_dsp's FFT and is too
// heavy-weight for the shared library. It still includes <eiffelbs/eiffelbs.h>
// so translation units including it keep seeing the ebs:: palette after the
// cutover.

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>   // juce::FFT (Spectral waveform display)
#include <eiffelbs/eiffelbs.h>

namespace ovt
{
    /** Waveform rendering display mode for the visualizer and curve editor. */
    enum class WaveformDisplayType
    {
        Line    = 0,   // Simple waveform line (outline only)
        Mirror  = 1,   // Mirrored bars (symmetric around center) - default
        Spectral = 2   // FFT magnitude spectrum rising from the bottom (EQ-like)
    };

    /** Shared waveform overlay rendering function used by both PitchVisualizer and PitchCurveEditor.
     *  Provides a consistent amplitude scale (halfH = plotArea.getHeight() * 0.35f) for all display types.
     *  @param g           Graphics context to draw into
     *  @param data        Pointer to audio sample data (normalized -1..1)
     *  @param numSamples  Number of samples in the data buffer
     *  @param plotArea    Target rectangle for rendering
     *  @param displayType  Which rendering style to use
     */
    /** Per-surface Spectral cache (#225): FFT magnitudes and bar bin-edges
        are recomputed only when new samples arrive (the data changes at the
        30 Hz push rate, paints run at presentation rate), and successive
        spectra are interpolated by the push phase so the bars animate
        continuously instead of stepping at the push rate. */
    struct SpectralCache
    {
        juce::Array<float> prevNorm;  // per-bin 0..1 dB-normalised magnitudes
        juce::Array<float> currNorm;
        juce::Array<int> barLo;
        juce::Array<int> barHi;
        int computedAtTotalWritten = -1;
        int barsForEdges = -1;
    };

    inline void drawSpectralOverlay (juce::Graphics& g, const float* data, int numSamples,
                                     juce::Rectangle<int> plotArea, SpectralCache* cache,
                                     int totalWritten, double phase)
    {
        const int fftOrder = 9;                       // 2^9 = 512 samples
        const int fftSize  = 1 << fftOrder;
        const int bufSize  = fftSize * 2;             // real->complex interleave
        if (data == nullptr || numSamples < fftSize)
            return;

        const int numBins = fftSize / 2;
        const float plotX = (float) plotArea.getX();
        const float plotW = (float) plotArea.getWidth();
        const float bottom = (float) plotArea.getBottom();
        const float maxH   = (float) plotArea.getHeight() * 0.95f;
        const int numBars = juce::jmax (64, (int) (plotW / 2.0f));

        // FFT into per-bin normalised magnitudes - only when new samples
        // arrived (or always, when uncached).
        const bool needsCompute = cache == nullptr || totalWritten != cache->computedAtTotalWritten;
        juce::Array<float> localNorm;
        const juce::Array<float>* normPrev = nullptr;
        const juce::Array<float>* normCurr = nullptr;

        if (! needsCompute)
        {
            normPrev = &cache->prevNorm;
            normCurr = &cache->currNorm;
        }
        else
        {
            juce::HeapBlock<float> fbuf (static_cast<size_t> (bufSize));
            const int offset = numSamples - fftSize;
            for (int i = 0; i < fftSize; ++i)
                fbuf[i] = data[offset + i];
            for (int i = fftSize; i < bufSize; ++i)
                fbuf[i] = 0.0f;

            juce::dsp::FFT fft (fftOrder);
            fft.performRealOnlyForwardTransform (fbuf.getData(), true);

            const float eps = 1.0e-6f;
            const float floorDb = 60.0f;
            juce::Array<float> computed (numBins);
            for (int b = 0; b < numBins; ++b)
            {
                const float re = fbuf[2 * b];
                const float im = fbuf[2 * b + 1];
                const float magLin = std::sqrt (re * re + im * im) / (float) fftSize;
                const float db = 20.0f * std::log10 (magLin + eps);
                computed.set (b, juce::jlimit (0.0f, 1.0f, (db + floorDb) / floorDb));
            }

            if (cache != nullptr)
            {
                cache->prevNorm = cache->currNorm;
                if (cache->prevNorm.size() != numBins)
                    cache->prevNorm = computed;
                cache->currNorm = computed;
                cache->computedAtTotalWritten = totalWritten;
                normPrev = &cache->prevNorm;
                normCurr = &cache->currNorm;
            }
            else
            {
                localNorm = computed;
                normCurr = &localNorm;
            }
        }

        // Bar bin edges (log frequency map) - built once per bar count.
        const float rMin = 0.0015f;  // lowest displayed frequency ratio (~30 Hz @ 44.1k)
        auto ratioToBin = [numBins, rMin] (float t)
        {
            const float ratio = rMin * std::pow (1.0f / rMin, t);
            return ratio * (float) numBins;
        };

        juce::Array<int> localLo, localHi;
        const juce::Array<int>* barLo = nullptr;
        const juce::Array<int>* barHi = nullptr;
        if (cache != nullptr && cache->barsForEdges == numBars)
        {
            barLo = &cache->barLo;
            barHi = &cache->barHi;
        }
        else
        {
            localLo.resize (numBars);
            localHi.resize (numBars);
            for (int i = 0; i < numBars; ++i)
            {
                const float t  = (float) i / (float) numBars;
                const float tN = (float) (i + 1) / (float) numBars;
                localLo.set (i, juce::jlimit (1, numBins - 1, (int) std::floor (ratioToBin (t))));
                localHi.set (i, juce::jlimit (1, numBins - 1, (int) std::ceil (ratioToBin (tN))));
            }
            if (cache != nullptr)
            {
                cache->barLo = localLo;
                cache->barHi = localHi;
                cache->barsForEdges = numBars;
                barLo = &cache->barLo;
                barHi = &cache->barHi;
            }
            else
            {
                barLo = &localLo;
                barHi = &localHi;
            }
        }

        const float ph = (float) juce::jlimit (0.0, 1.0, phase);
        juce::Path specPath;
        specPath.startNewSubPath (plotX, bottom);
        for (int i = 0; i <= numBars; ++i)
        {
            float norm = 0.0f;
            if (i < numBars)
            {
                for (int b = (*barLo)[i]; b <= (*barHi)[i]; ++b)
                {
                    float v = (*normCurr)[b];
                    if (normPrev != nullptr && normPrev->size() == numBins)
                        v = (*normPrev)[b] + (v - (*normPrev)[b]) * ph;
                    norm = juce::jmax (norm, v);
                }
            }
            const float t = (float) i / (float) numBars;
            const float x = plotX + plotW * t;
            const float y = bottom - norm * maxH;
            specPath.lineTo (x, y);
        }
        specPath.lineTo (plotX + plotW, bottom);
        specPath.closeSubPath();

        juce::ColourGradient grad (juce::Colour (0x33ffffff), 0.0f, bottom - maxH,
                                   juce::Colour (0x10ffffff), 0.0f, bottom, false);
        g.setFillType (grad);
        g.fillPath (specPath);

        g.setColour (juce::Colour (0x66ffffff));
        g.strokePath (specPath, juce::PathStrokeType (1.0f));
    }

    inline void drawWaveformOverlay (juce::Graphics& g, const float* data, int numSamples,
                                     juce::Rectangle<int> plotArea, WaveformDisplayType displayType,
                                     const float* prevData = nullptr, int prevNumSamples = 0,
                                     double phase = 1.0)
    {
        if (data == nullptr || numSamples <= 0) return;

        const float midY = (float) plotArea.getCentreY();
        const float halfH = (float) plotArea.getHeight() * 0.35f;
        const float plotW = (float) plotArea.getWidth();
        const float plotX = (float) plotArea.getX();

        // #225: interpolate toward the previous block by the push phase so
        // the waveform morphs continuously between 30 Hz pushes instead of
        // jumping wholesale every 33 ms under presentation-rate paints.
        const bool blendPrev = prevData != nullptr && prevNumSamples == numSamples && phase < 1.0;
        auto blendedSample = [data, prevData, blendPrev, phase] (int i)
        {
            const float cur = data[i];
            return blendPrev ? prevData[i] + (cur - prevData[i]) * (float) phase : cur;
        };

        switch (displayType)
        {
            case WaveformDisplayType::Line:
            {
                // Simple waveform line (outline only, 0.6 opacity)
                juce::Path wavePath;
                wavePath.startNewSubPath (plotX, midY);
                for (int i = 0; i < numSamples; ++i)
                {
                    const float x = plotX + plotW * (float) i / (float) numSamples;
                    const float amp = blendedSample (i) * halfH;
                    wavePath.lineTo (x, midY - amp);
                }
                g.setColour (juce::Colour (0x66ffffff)); // 0.4 opacity
                g.strokePath (wavePath, juce::PathStrokeType (1.0f));
                break;
            }
            case WaveformDisplayType::Mirror:
            default:
            {
                // Mirrored bars (symmetric around center)
                juce::Path wavePath;
                const int step = juce::jmax (1, numSamples / plotArea.getWidth());
                for (int x = plotArea.getX(); x < plotArea.getRight(); x += 2)
                {
                    const int sampleIdx = juce::jmap (x, plotArea.getX(), plotArea.getRight() - 1, 0, numSamples - 1);
                    const int endIdx = juce::jmin (sampleIdx + step, numSamples - 1);
                    float maxAbs = 0.0f;
                    for (int i = sampleIdx; i <= endIdx; ++i)
                        maxAbs = juce::jmax (maxAbs, std::abs (blendedSample (i)));
                    const float barH = maxAbs * halfH;
                    wavePath.addRoundedRectangle ((float) x, midY - barH, 2.0f, barH * 2.0f, 1.0f);
                }
                g.setColour (juce::Colour (0x18ffffff));
                g.fillPath (wavePath);
                break;
            }
            case WaveformDisplayType::Spectral:
            {
                // Uncached path (surfaces that own a SpectralCache call
                // drawSpectralOverlay directly for reuse + interpolation).
                drawSpectralOverlay (g, data, numSamples, plotArea, nullptr, -1, 1.0);
                break;
            }
        }
    }
}
