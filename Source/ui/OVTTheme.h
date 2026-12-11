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
    /** Per-surface Spectral cache (#225): FFT magnitudes are recomputed
        only when new samples arrive (the data changes at the 30 Hz push
        rate, paints run at presentation rate), successive spectra are
        interpolated by the push phase so the bars animate continuously
        instead of stepping at the push rate, and bars sample the
        magnitudes at fractional bin positions (log-frequency domain) so
        the curve is continuous even where bins are sparse. */
    struct SpectralCache
    {
        juce::Array<float> prevNorm;  // per-bin 0..1 dB-normalised magnitudes, spatially smoothed
        juce::Array<float> currNorm;
        int computedAtTotalWritten = -1;
    };

    inline void drawSpectralOverlay (juce::Graphics& g, const float* data, int numSamples,
                                     juce::Rectangle<int> plotArea, SpectralCache* cache,
                                     int totalWritten, double phase)
    {
        const int fftOrder = 12;                      // 2^12 = 4096 samples, Hann-windowed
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
            // Hann window: without it, a rectangular window's leakage from
            // the strong fundamental smears neighbouring bins into blocks.
            const float twoPiOverN = 6.283185307179586f / (float) (fftSize - 1);
            for (int i = 0; i < fftSize; ++i)
                fbuf[i] = data[offset + i] * 0.5f * (1.0f - std::cos (twoPiOverN * (float) i));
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
                // x2 compensates the Hann coherent gain (0.5) so levels stay
                // comparable to the previous rectangular window.
                const float magLin = std::sqrt (re * re + im * im) * 2.0f / (float) fftSize;
                const float db = 20.0f * std::log10 (magLin + eps);
                computed.set (b, juce::jlimit (0.0f, 1.0f, (db + floorDb) / floorDb));
            }

            // Spatial smoothing (1-2-1 kernel in the dB domain): removes
            // bin-to-bin jitter; the fractional sampling below removes the
            // plateau steps between sparse low-frequency bins.
            {
                juce::Array<float> smoothed (numBins);
                for (int b = 0; b < numBins; ++b)
                {
                    const float lo = computed [juce::jmax (0, b - 1)];
                    const float hi = computed [juce::jmin (numBins - 1, b + 1)];
                    smoothed.set (b, 0.25f * (lo + hi) + 0.5f * computed[b]);
                }
                computed = smoothed;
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

        // Log frequency map, sampled fractionally: at the low end a bar
        // spans a fraction of a bin, so integer bin ranges plateau into
        // giant steps; sampling the (smoothed, dB-domain) magnitudes at
        // the exact fractional bin position makes the curve vary
        // continuously across the whole width.
        const float rMin = 0.0015f;  // lowest displayed frequency ratio (~30 Hz @ 44.1k)
        auto ratioToBin = [numBins, rMin] (float t)
        {
            const float ratio = rMin * std::pow (1.0f / rMin, t);
            return ratio * (float) numBins;
        };

        auto normAt = [numBins] (const juce::Array<float>& arr, float binPos)
        {
            const int b0 = juce::jlimit (0, numBins - 2, (int) std::floor (binPos));
            const float f = juce::jlimit (0.0f, 1.0f, binPos - (float) b0);
            return arr[b0] + (arr[b0 + 1] - arr[b0]) * f;
        };

        const float ph = (float) juce::jlimit (0.0, 1.0, phase);

        // Bar heights first (interpolated between cached spectra).
        juce::Array<float> ys (numBars + 1);
        for (int i = 0; i <= numBars; ++i)
        {
            float norm = 0.0f;
            if (i < numBars)
            {
                const float binCentre = ratioToBin ((float) (i + 0.5) / (float) numBars);
                float v = normAt (*normCurr, binCentre);
                if (normPrev != nullptr && normPrev->size() == numBins)
                {
                    const float pv = normAt (*normPrev, binCentre);
                    v = pv + (v - pv) * ph;
                }
                norm = v;
            }
            ys.set (i, bottom - norm * maxH);
        }

        // Catmull-Rom spline through the bar points: a polyline through
        // per-bar maxima reads as giant rectangles (the EQ-analyser look
        // everywhere else is a smooth curve); the spline through the same
        // points is the standard rendering of it.
        auto pointAt = [&] (int idx)
        {
            idx = juce::jlimit (0, numBars, idx);
            return juce::Point<float> (plotX + plotW * (float) idx / (float) numBars, ys[idx]);
        };

        juce::Path specPath;
        specPath.startNewSubPath (plotX, bottom);
        specPath.lineTo (pointAt (0));
        for (int i = 0; i < numBars; ++i)
        {
            const auto p0 = pointAt (i);
            const auto p1 = pointAt (i + 1);
            const auto pm = pointAt (i - 1);
            const auto pp = pointAt (i + 2);
            const juce::Point<float> c1 (p0.x + (p1.x - pm.x) / 6.0f, p0.y + (p1.y - pm.y) / 6.0f);
            const juce::Point<float> c2 (p1.x - (pp.x - p0.x) / 6.0f, p1.y - (pp.y - p0.y) / 6.0f);
            specPath.cubicTo (c1.x, c1.y, c2.x, c2.y, p1.x, p1.y);
        }
        specPath.lineTo (plotX + plotW, bottom);
        specPath.closeSubPath();

        // Light-grey fill + cap: an accent tint was tried and reverted on
        // human verdict - the spectrum is a bonus layer, the sung/tuned/
        // harmony lines drawn over it carry the information and stay the
        // focus. (The spline + FFT improvements above are kept.)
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
