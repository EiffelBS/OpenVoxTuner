// PitchVisualizer.cpp
// OpenVoxTuner DSP module
// Copyright (C) 2026 EiffelBS. Licensed under AGPLv3.



#include "PitchVisualizer.h"
#include "OVTFonts.h"
#include <cmath>
#include "OVTTheme.h"
#include "OVTLanguages.h"
#include "ScrollMetricsLog.h"

namespace ui
{
    // === Theme colours ===
    const juce::Colour PitchVisualizer::kBg              = juce::Colour (0x4015151b);
    const juce::Colour PitchVisualizer::kGrid            = juce::Colour (0x20ffffff);
    const juce::Colour PitchVisualizer::kInputColour     = juce::Colour (0xffe91e63).withAlpha (0.4f);
    const juce::Colour PitchVisualizer::kOutputColour    = juce::Colour (0xff00e676);
    const juce::Colour PitchVisualizer::kScaleLineColour = juce::Colour (0x10ffffff);
    const juce::Colour PitchVisualizer::kHarmonyColour   = juce::Colour (0xff1A9AF0).withAlpha (0.7f);

    // === SVG icons (Lucide-style, 24x24 viewBox) ===
    // Placeholder colour #010101 is replaced at setup time for each state.
    static const char* svgAutoCenter = R"(<svg viewBox="0 0 24 24" fill="none" stroke="#010101" stroke-width="2" stroke-linecap="round"><circle cx="12" cy="12" r="6"/><line x1="12" y1="2" x2="12" y2="5"/><line x1="12" y1="19" x2="12" y2="22"/><line x1="2" y1="12" x2="5" y2="12"/><line x1="19" y1="12" x2="22" y2="12"/></svg>)";
static const char* svgZoomIn = R"(<svg viewBox="0 0 24 24" fill="none" stroke="#010101" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="11" cy="11" r="8"/><line x1="21" y1="21" x2="16.65" y2="16.65"/><line x1="11" y1="8" x2="11" y2="14"/><line x1="8" y1="11" x2="14" y2="11"/></svg>)";

    static const char* svgZoomOut = R"(<svg viewBox="0 0 24 24" fill="none" stroke="#010101" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="11" cy="11" r="8"/><line x1="21" y1="21" x2="16.65" y2="16.65"/><line x1="8" y1="11" x2="14" y2="11"/></svg>)";

    static const char* svgScrollUp = R"(<svg viewBox="0 0 24 24" fill="none" stroke="#010101" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><polyline points="18 15 12 9 6 15"/></svg>)";

    static const char* svgScrollDown = R"(<svg viewBox="0 0 24 24" fill="none" stroke="#010101" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><polyline points="6 9 12 15 18 9"/></svg>)";

    static const char* svgReset = R"(<svg viewBox="0 0 24 24" fill="none" stroke="#010101" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><line x1="18" y1="6" x2="6" y2="18"/><line x1="6" y1="6" x2="18" y2="18"/></svg>)";

    // Helper: create a Drawable from SVG XML, replacing placeholder colour.
    static std::unique_ptr<juce::Drawable> createDrawableFromSVG (
        const char* svgXml, juce::Colour colour)
    {
        auto xml = juce::XmlDocument::parse (svgXml);
        if (xml == nullptr) return std::make_unique<juce::DrawablePath>();
        auto d = juce::Drawable::createFromSVG (*xml);
        if (d == nullptr) return std::make_unique<juce::DrawablePath>();
        d->replaceColour (juce::Colour (0xff010101), colour);
        return d;
    }

    PitchVisualizer::PitchVisualizer()
    {
        inputHistory.clear();
        outputHistory.clear();
        for (int i = 0; i < historySize; ++i)
        {
            inputHistory.add (0.0f);
            outputHistory.add (0.0f);
        }
        harmonyHistory.clear();
        for (int v = 0; v < maxHarmonyVoices; ++v)
        {
            juce::Array<float> h;
            for (int i = 0; i < historySize; ++i) h.add (0.0f);
            harmonyHistory.add (h);
        }

        addAndMakeVisible (pianoKeyboard);
        // The piano keyboard is display-only: do NOT let it swallow mouse
        // events (wheel / pinch) meant for the visualizer, which would block
        // scroll & zoom when the cursor is over the left piano strip.
        // Mirrors the Curve Editor's setup.
        pianoKeyboard.setInterceptsMouseClicks (false, false);
        pianoKeyboard.setRange (static_cast<int> (ovtdsp::hzToMidiFloat (fMin)),
                                static_cast<int> (ovtdsp::hzToMidiFloat (fMax)));

        // === SVG icon buttons (order: zoom, scroll, reset) ===
        setupIconBtn (zoomInButton,    svgZoomIn,    ovt::tr(ovt::Keys::kTooltipZoomIn));
        setupIconBtn (zoomOutButton,   svgZoomOut,   ovt::tr(ovt::Keys::kTooltipZoomOut));
        setupIconBtn (scrollUpButton,  svgScrollUp,  ovt::tr(ovt::Keys::kTooltipScrollUp));
        setupIconBtn (scrollDownButton,svgScrollDown,ovt::tr(ovt::Keys::kTooltipScrollDown));
        setupIconBtn (resetViewButton, svgReset,     ovt::tr(ovt::Keys::kTooltipResetView));

        zoomInButton.onClick     = [this] { zoomIn(); };
        zoomOutButton.onClick    = [this] { zoomOut(); };
        scrollUpButton.onClick   = [this] { scrollUp(); };
        scrollDownButton.onClick = [this] { scrollDown(); };
        resetViewButton.onClick  = [this] { resetView(); };

        // Auto-center toggle (#136 follow-up): left of the zoom cluster.
        // Gestures never change the flag any more (menu / this button are
        // the only writers, UI.32); the button state is driven from
        // setAutoCenter so menu and button can never disagree.
        setupIconBtn (autoCenterButton, svgAutoCenter, ovt::tr(ovt::Keys::kTooltipAutoCenter));
        autoCenterButton.setClickingTogglesState (true);
        autoCenterButton.onClick = [this]
        {
            setAutoCenter (autoCenterButton.getToggleState());
            if (onAutoCenterChanged)
                onAutoCenterChanged (autoCenter);
        };

        targetFMin = fMin;
        targetFMax = fMax;

        // Allocate the spectral ring buffer (recent audio samples for the FFT view).
        waveformRing.setSize (1, kWaveRingCapacity);

        // #225 retune: request 240 Hz like the CurveEditor (a fresh repaint
        // request before every presentation vsync; the peer caps paints at
        // the display rate). Safe only because every smoothing factor in
        // timerCallback is wall-time-based now - see there.
        startTimerHz (240);
    }

    PitchVisualizer::~PitchVisualizer()
    {
        // Theme broadcast teardown must precede member destruction.
        ebs::unsubscribeTheme (this);
        stopTimer();
    }

    void PitchVisualizer::setupIconBtn (juce::DrawableButton& btn, const char* svgXml,
                                         const juce::String& tooltip, bool /*isToggle*/)
    {
        // Strokes follow the active palette: unlike the inner plot, this
        // toolbar's backdrop is themed, so fixed-bright glyphs vanish on
        // the Light background.
        auto normal = createDrawableFromSVG (svgXml, ebs::text().withAlpha (0.75f));
        auto over   = createDrawableFromSVG (svgXml, ebs::text());
        auto down   = createDrawableFromSVG (svgXml, ebs::accent());
        btn.setImages (normal.get(), over.get(), down.get());
        btn.setTooltip (tooltip);
        btn.setColour (juce::DrawableButton::backgroundColourId,     ebs::accent().withAlpha (0.2f));
        btn.setColour (juce::DrawableButton::backgroundOnColourId,   ebs::accent().withAlpha (0.4f));
        btn.setColour (juce::DrawableButton::textColourId,           juce::Colours::white);
        addAndMakeVisible (btn);
        ebs::subscribeTheme (this);   // idempotent; one subscription suffices
    }

    void PitchVisualizer::themeChanged() { restyleToolbarIcons(); }

    void PitchVisualizer::restyleToolbarIcons()
    {
        const std::pair<juce::DrawableButton*, const char*> skins[] =
        {
            { &zoomInButton,     svgZoomIn },
            { &zoomOutButton,    svgZoomOut },
            { &scrollUpButton,   svgScrollUp },
            { &scrollDownButton, svgScrollDown },
            { &resetViewButton,  svgReset },
            { &autoCenterButton, svgAutoCenter }
        };
        for (auto& s : skins)
        {
            auto normal = createDrawableFromSVG (s.second, ebs::text().withAlpha (0.75f));
            auto over   = createDrawableFromSVG (s.second, ebs::text());
            auto down   = createDrawableFromSVG (s.second, ebs::accent());
            s.first->setImages (normal.get(), over.get(), down.get());
        }
    }

    void PitchVisualizer::stampTracePush()
    {
        const double nowMs = juce::Time::getMillisecondCounterHiRes();
        if (tracePushLastMs >= 0.0)
        {
            const double dtMs = nowMs - tracePushLastMs;
            if (dtMs >= 5.0 && dtMs <= 200.0)
                tracePushPeriodMs = tracePushPeriodMs * 0.8 + dtMs * 0.2;
        }
        tracePushLastMs = nowMs;
    }

    void PitchVisualizer::pushInputPitch (float hz)
    {
        stampTracePush();
        if (inputHistory.size() >= historySize) inputHistory.remove (0);
        inputHistory.add (hz);
        latestInputHz = hz;
    }

    void PitchVisualizer::pushOutputPitch (float hz)
    {
        stampTracePush();
        if (outputHistory.size() >= historySize) outputHistory.remove (0);
        outputHistory.add (hz);
        latestOutputHz = hz;
    }

    void PitchVisualizer::setNoteInfo (const ovtdsp::NoteInfo& info)
    {
        noteInfo = info;
    }

    void PitchVisualizer::setScaleIntervals (const juce::Array<int>& intervals)
    {
        scaleIntervals = intervals;
        pianoKeyboard.setScaleIntervals (intervals);
    }

    void PitchVisualizer::setHarmonyFrequencies (const juce::Array<float>& freqs)
    {
        for (int v = 0; v < maxHarmonyVoices; ++v)
        {
            float value = 0.0f;
            if (v < freqs.size()) value = freqs[v];
            auto& h = harmonyHistory.getReference (v);
            if (h.size() >= historySize) h.remove (0);
            h.add (value);
        }
    }

    void PitchVisualizer::setWaveformOverlay (const float* samples, int numSamples, double sampleRate)
    {
        if (samples == nullptr || numSamples <= 0)
        {
            hasWaveform = false;
            return;
        }
        // Keep the most recent audio block for the Line / Mirror display types
        // (unchanged behaviour). The previous block is retained so paint()
        // can interpolate between blocks by the push phase (#225) instead
        // of jumping wholesale at every 30 Hz push.
        waveformPrevBuffer.makeCopyOf (waveformBuffer);
        waveformBuffer.setSize (1, numSamples, false, false, true);
        waveformBuffer.copyFrom (0, 0, samples, numSamples);
        waveformSampleRate = sampleRate;

        // Append into the ring buffer so the Spectral (FFT) view can always build
        // a >= 4096-sample window from recent audio, regardless of the host block size.
        const int cap = kWaveRingCapacity;
        const int n = juce::jmin (numSamples, cap);
        for (int i = 0; i < n; ++i)
        {
            waveformRing.setSample (0, waveformRingWritePos, samples[i]);
            waveformRingWritePos = (waveformRingWritePos + 1) % cap;
        }
        waveformTotalWritten += numSamples;
        hasWaveform = true;
    }

    void PitchVisualizer::paintWaveformOverlay (juce::Graphics& g, juce::Rectangle<int> plotArea)
    {
        if (! hasWaveform) return;

        // Push phase for the waveform animation interpolation (#225): the
        // waveform pushes ride the same editor tick as the trace pushes
        // whose stamps tracePhase uses in paint().
        const double waveformPhase = tracePushLastMs >= 0.0
            ? juce::jlimit (0.0, (juce::Time::getMillisecondCounterHiRes() - tracePushLastMs) / tracePushPeriodMs, 1.0)
            : 1.0;

        // The Spectral (FFT) view needs a contiguous >= 4096-sample window, which we
        // rebuild from the ring buffer of recent samples.
        if (currentDisplayType == static_cast<int> (ovt::WaveformDisplayType::Spectral))
        {
            const int cap = kWaveRingCapacity;
            const int available = juce::jmin (cap, waveformTotalWritten);
            if (available < (1 << 12)) return;  // need at least fftSize (4096) samples

            // Flatten the most recent `available` samples (oldest -> newest) into a
            // contiguous tail buffer ending just before the ring write position.
            const int tailStart = (waveformRingWritePos - available + cap) % cap;
            waveformTailBuffer.setSize (1, available, false, false, true);
            if (tailStart + available <= cap)
                waveformTailBuffer.copyFrom (0, 0, waveformRing, 0, tailStart, available);
            else
            {
                const int first = cap - tailStart;
                waveformTailBuffer.copyFrom (0, 0, waveformRing, 0, tailStart, first);
                waveformTailBuffer.copyFrom (0, first, waveformRing, 0, 0, available - first);
            }

            ovt::drawSpectralOverlay (g, waveformTailBuffer.getReadPointer (0),
                                      available, plotArea, &spectralCache,
                                      waveformTotalWritten, waveformPhase);
            return;
        }

        if (waveformBuffer.getNumSamples() == 0) return;
        ovt::drawWaveformOverlay (g, waveformBuffer.getReadPointer (0),
                                  waveformBuffer.getNumSamples(), plotArea,
                                  static_cast<ovt::WaveformDisplayType> (currentDisplayType),
                                  waveformPrevBuffer.getNumSamples() > 0 ? waveformPrevBuffer.getReadPointer (0) : nullptr,
                                  waveformPrevBuffer.getNumSamples(),
                                  waveformPhase);
    }

    float PitchVisualizer::hzToY (float hz, int height) const
    {
        if (hz <= 0.0f) return static_cast<float> (height);
        // Continuous float range (#225 vertical cran): this used to read the
        // piano strip's INTEGER midi bounds, so grid and traces stayed
        // anchored to whole semitones while fMin/fMax drifted fractionally
        // during auto-center - then the whole image jumped a key row at
        // once. The strip keeps its integer rows (its own quantisation);
        // the plotted image now follows the continuous view range.
        const float midiF = ovtdsp::hzToMidiFloat (hz);
        const float lowestMidiF = ovtdsp::hzToMidiFloat (fMin);
        const float highestMidiF = ovtdsp::hzToMidiFloat (fMax);
        const float range = juce::jmax (1.0f, highestMidiF - lowestMidiF);
        const float t = (midiF - lowestMidiF) / range;
        return height * (1.0f - juce::jlimit (0.0f, 1.0f, t));
    }

    float PitchVisualizer::yToHz (float y, int height) const
    {
        if (height <= 0) return 0.0f;
        const float t = 1.0f - juce::jlimit (0.0f, 1.0f, y / static_cast<float> (height));
        // Continuous range, inverse of hzToY above.
        const float lowestMidiF = ovtdsp::hzToMidiFloat (fMin);
        const float highestMidiF = ovtdsp::hzToMidiFloat (fMax);
        const float range = juce::jmax (1.0f, highestMidiF - lowestMidiF);
        const float midiF = lowestMidiF + t * range;
        return ovtdsp::midiToHz (midiF);
    }

    void PitchVisualizer::mouseMove (const juce::MouseEvent& e)
    {
        const int headerH = juce::jmin (50, getHeight() / 4);
        const int pianoW = pianoKeyboard.getWidth() > 0 ? pianoKeyboard.getWidth() : 60;
        const auto plotArea = juce::Rectangle<int> (pianoW, headerH, getWidth() - pianoW, getHeight() - headerH);

        auto pos = e.getPosition();
        if (plotArea.contains (pos))
        {
            isMouseOverPlot = true;
            hoverHz = yToHz (static_cast<float> (pos.y - plotArea.getY()), plotArea.getHeight());
        }
        else
        {
            isMouseOverPlot = false;
            hoverHz = 0.0f;
        }
        repaint();
    }

    void PitchVisualizer::mouseExit (const juce::MouseEvent&)
    {
        isMouseOverPlot = false;
        hoverHz = 0.0f;
        repaint();
    }

juce::Rectangle<int> PitchVisualizer::legendPanelRect() const
{
    const auto legendFont = ovt::fontLegend();
    const auto hintFont = ovt::fontLegendHint();
    auto textW = [] (const juce::Font& f, const juce::String& t)
    {
        return (int) std::ceil (juce::GlyphArrangement::getStringWidth (f, t));
    };

    const int padX = 8, swatchW = 10, itemGap = 10;
    int row1W = padX + swatchW + 4 + textW (legendFont, ovt::tr (ovt::Keys::kLegendInput));
    row1W += itemGap + swatchW + 4 + textW (legendFont, ovt::tr (ovt::Keys::kLegendOutput));
    if (showHarmonies)
        row1W += itemGap + swatchW + 4 + textW (legendFont, ovt::tr (ovt::Keys::kLegendHarmony));
    row1W += padX;

    const int row2W = padX + textW (hintFont, ovt::tr (ovt::Keys::kLegendScrollHint)) + 12
                    + textW (hintFont, ovt::tr (ovt::Keys::kLegendZoomHint)) + padX;

    const juce::String statsText = juce::String (static_cast<int> (percentInTune)) + "% "
                                 + ovt::tr (ovt::Keys::kLegendInTune);
    int row3W = padX + textW (hintFont, statsText);
    if (centsHistory.size() > 0)
        row3W += 8 + textW (hintFont, "avg:" + juce::String (static_cast<int> (avgCents)) + "c");
    row3W += padX;

    const int panelW = juce::jlimit (150, 240, juce::jmax (row1W, juce::jmax (row2W, row3W)));
    const int panelH = 6 + 3 * 13 + 6;
    return { getWidth() - panelW - 4, getHeight() - panelH - 4, panelW, panelH };
}
    void PitchVisualizer::paint (juce::Graphics& g)
    {
        // #225: bracket every paint for the ScrollMetrics protocol.
        const ebs::ScrollMetrics::PaintScope paintScope (scrollMetrics);

        const auto b = getLocalBounds();
        const int W = b.getWidth();
        const int H = b.getHeight();

        const int headerH = juce::jmin (50, H / 4);
        const int pianoW = pianoKeyboard.getWidth() > 0 ? pianoKeyboard.getWidth() : 60;
        const auto plotArea = juce::Rectangle<int> (pianoW, headerH, W - pianoW, H - headerH);

        // === Background ===
        g.fillAll (ebs::vizBg());

        // === Modern header strip ===
        {
            g.setColour (ebs::vizHeaderBg());
            g.fillRect (0, 0, W, headerH);
            // No accent separator under the header strip (human verdict:
            // a lone blue line on top with none below or at the sides).

            const int badgeH = headerH - 12;
            const int badgeY = (headerH - badgeH) / 2;
            const int noteAreaX = 14;
            const int curW = static_cast<int> (std::round (badgeAnimW));

            // ---- Unified animated note badge ----
            {
                const bool splitMode = noteInfo.valid
                                       && noteInfo.targetName != noteInfo.name;

                // Badge background: one dark chip in the shared palette
                // (the previous saturated red/green fills clashed with the
                // design system and drew the eye from the traces). The
                // sung/corrected distinction is carried by the text colours
                // (input pink / output green, as in the traces and legend)
                // and a hairline divider at the animated split.
                g.setColour (ebs::bgPanel().withAlpha (0.9f));
                g.fillRoundedRectangle ((float) noteAreaX, (float) badgeY,
                                        (float) curW, (float) badgeH, 6.0f);

                if (splitMode)
                {
                    const int splitPx = static_cast<int> (std::round (badgeSplitX));
                    g.setColour (ebs::panelBorder().withAlpha (0.8f));
                    g.drawVerticalLine (noteAreaX + splitPx, (float) badgeY + 4.0f,
                                        (float) badgeY + (float) badgeH - 4.0f);
                    g.setColour (ebs::panelBorder());
                    g.drawRoundedRectangle ((float) noteAreaX, (float) badgeY,
                                            (float) curW, (float) badgeH, 6.0f, 1.0f);
                }
                else if (noteInfo.valid)
                {
                    g.setColour (juce::Colour (0xff4caf50).withAlpha (0.55f));
                    g.drawRoundedRectangle ((float) noteAreaX, (float) badgeY,
                                            (float) curW, (float) badgeH, 6.0f, 1.0f);
                }
                else
                {
                    g.setColour (ebs::panelBorder());
                    g.drawRoundedRectangle ((float) noteAreaX, (float) badgeY,
                                            (float) curW, (float) badgeH, 6.0f, 1.0f);
                }

                // Text
                g.setFont (ovt::fontNoteLarge());
                if (! noteInfo.valid)
                {
                    g.setColour (ebs::textDim());
                    g.drawText ("--", noteAreaX, badgeY, curW, badgeH,
                                juce::Justification::centred);
                }
                else if (splitMode)
                {
                    const int splitPx = static_cast<int> (std::round (badgeSplitX));
                    // Brighter than the trace stroke colour: kInputColour is
                    // tuned for 1.5 px lines on vizBg and reads dim as text
                    // on the dark chip (human feedback: the false note must
                    // stay instantly readable).
                    g.setColour (kInputColour.brighter (0.45f));
                    g.drawText (noteInfo.name, noteAreaX, badgeY, splitPx, badgeH,
                                juce::Justification::centred);
                    g.setColour (juce::Colour (0xff66bb6a));
                    g.drawText (noteInfo.targetName,
                                noteAreaX + splitPx, badgeY, curW - splitPx, badgeH,
                                juce::Justification::centred);
                }
                else
                {
                    g.setColour (juce::Colour (0xff66bb6a));
                    g.drawText (noteInfo.name, noteAreaX, badgeY, curW, badgeH,
                                juce::Justification::centred);
                }

                // Deviation is read on the LED meter right of the badge:
                // a second needle/numeric display here was tried and removed -
                // two deviation displays confused more than they informed.
            }

            // ---- LED-grid VU meter ----
            {
                const float cents = noteInfo.valid ? noteInfo.cents : 0.0f;
                constexpr int segmentsPerSide = 8;
                constexpr int totalSegments = 2 * segmentsPerSide + 1;
                constexpr float centsPerSegment = 50.0f / (float) segmentsPerSide;
                constexpr int meterFixedW = 300;
                // Center the meter in the full plugin width; clamp so it
                // never overlaps the badge (left) or the toolbar buttons (right).
                const int meterW = juce::jmin (meterFixedW, juce::jmax (160, W / 2));
                const int btnZoneW = 6 * 20 + 5 * 3 + 16;
                const int badgeRight = noteAreaX + curW + 8;
                const int minLeft = badgeRight;
                const int maxLeft = W - btnZoneW - meterW;
                const int idealLeft = (W - meterW) / 2;
                const int meterLeft = juce::jlimit (minLeft, juce::jmax (minLeft, maxLeft), idealLeft);
                const int meterY = badgeY + 3;
                const int meterH = badgeH - 6;

                if (meterW > 80 && noteInfo.valid)
                {
                    constexpr int segGap = 2;
                    constexpr int segCount = totalSegments;
                    const int totalGaps = (segCount - 1) * segGap;
                    const int segW = (meterW - totalGaps) / segCount;
                    const int segWClamped = juce::jmax (6, segW);
                    g.setColour (juce::Colour (0x2215151b));
                    g.fillRoundedRectangle ((float) meterLeft - 4, (float) meterY - 2,
                                            (float) (meterW + 8), (float) (meterH + 4), 4.0f);

                    static const juce::Colour segmentColors[segmentsPerSide + 1] = {
                        juce::Colour (0xff4caf50),
                        juce::Colour (0xff66bb6a), juce::Colour (0xff8bc34a),
                        juce::Colour (0xffcddc39), juce::Colour (0xffffeb3b),
                        juce::Colour (0xffff9800), juce::Colour (0xffff5722),
                        juce::Colour (0xfff44336), juce::Colour (0xffd32f2f)
                    };

                    for (int i = 0; i < segCount; ++i)
                    {
                        int offset = i - segmentsPerSide;
                        int absOffset = std::abs (offset);
                        float threshold = (float) absOffset * centsPerSegment;
                        bool isActive = false;
                        if (offset == 0)
                            isActive = (std::abs (cents) < centsPerSegment * 0.5f && std::abs (cents) >= 0.001f);
                        else if (offset > 0)
                            isActive = (cents >= threshold);
                        else
                            isActive = (cents <= -threshold);

                        int segX = meterLeft + i * (segWClamped + segGap);
                        int segY = meterY;
                        int sH = meterH;
                        if (absOffset == 0) { segY -= 1; sH += 2; }

                        juce::Colour baseCol = (absOffset == 0)
                            ? juce::Colour (0xff00bcd4)
                            : segmentColors[juce::jmin (absOffset, segmentsPerSide)];

                        if (isActive)
                        {
                            g.setColour (baseCol);
                            g.fillRoundedRectangle ((float) segX, (float) segY,
                                                    (float) segWClamped, (float) sH, 2.5f);
                            g.setColour (baseCol.brighter (0.3f).withAlpha (0.5f));
                            g.fillRoundedRectangle ((float) (segX + 1), (float) (segY + 1),
                                                    (float) (segWClamped - 2), (float) (sH - 3), 1.5f);
                            if (absOffset == 0)
                            {
                                g.setColour (juce::Colour (0xffffffff).withAlpha (0.3f));
                                g.fillRoundedRectangle ((float) (segX + 1), (float) (segY + 1),
                                                        (float) (segWClamped - 2), (float) (sH - 2), 2.0f);
                            }
                        }
                        else
                        {
                            g.setColour (baseCol.withAlpha (0.12f));
                            g.fillRoundedRectangle ((float) segX, (float) segY,
                                                    (float) segWClamped, (float) sH, 2.5f);
                        }

                        g.setColour (juce::Colour (0x22ffffff));
                        g.drawRoundedRectangle ((float) segX, (float) segY,
                                                (float) segWClamped, (float) sH, 2.5f, 0.5f);
                        if (absOffset == 0)
                        {
                            g.setColour (juce::Colour (0x8800bcd4));
                            g.drawRoundedRectangle ((float) (segX - 1), (float) (segY - 1),
                                                    (float) (segWClamped + 2), (float) (sH + 2), 3.0f, 1.5f);
                        }
                    }

                    // No "0" label under the centre segment (human verdict:
                    // it read as a stray mini glyph under the meter).
                }
            }
        }

        // === Plot area: pitch curves ===
        g.saveState();
        g.reduceClipRegion (plotArea);

        // Waveform overlay (Line / Mirror / Spectral) drawn first so the octave,
        // scale and pitch curves paint on top of it.
        paintWaveformOverlay (g, plotArea);

        // --- Y-axis frequency labels (Hz) ---
        {
            const int lowestMidi  = static_cast<int> (std::ceil (ovtdsp::hzToMidiFloat (fMin)));
            const int highestMidi = static_cast<int> (std::floor (ovtdsp::hzToMidiFloat (fMax)));
            g.setFont (ovt::fontYAxis());
            g.setColour (juce::Colour (0x44ffffff));
            // Draw labels for C notes on the right edge of the plot
            const int firstC = (lowestMidi % 12 == 0)
                                 ? lowestMidi
                                 : lowestMidi + (12 - lowestMidi % 12);
            for (int midi = firstC; midi <= highestMidi; midi += 12)
            {
                const float hz = ovtdsp::midiToHz (static_cast<float> (midi));
                const float y = plotArea.getY() + hzToY (hz, plotArea.getHeight());
                const int yi = static_cast<int> (y);
                const juce::String hzLabel = juce::String (static_cast<int> (std::round (hz)));
                g.drawText (hzLabel + " Hz", plotArea.getRight() - 50, yi - 10, 48, 12,
                            juce::Justification::centredRight);
            }
        }

        // --- Dynamic octave reference lines (C notes) ---
        {
            const int lowestMidi  = static_cast<int> (std::ceil (ovtdsp::hzToMidiFloat (fMin)));
            const int highestMidi = static_cast<int> (std::floor (ovtdsp::hzToMidiFloat (fMax)));
            const int firstC = (lowestMidi % 12 == 0)
                                 ? lowestMidi
                                 : lowestMidi + (12 - lowestMidi % 12);

            g.setColour (kGrid.brighter (0.15f));
            for (int midi = firstC; midi <= highestMidi; midi += 12)
            {
                const float hz = ovtdsp::midiToHz (static_cast<float> (midi));
                const float y = plotArea.getY() + hzToY (hz, plotArea.getHeight());
                const int yi = static_cast<int> (y);
                g.drawHorizontalLine (yi,
                                      static_cast<float> (plotArea.getX()),
                                      static_cast<float> (plotArea.getRight()));
                const int oct = ovtdsp::midiToOctave (midi);
                const juce::String label = "C" + juce::String (oct);
                g.setFont (ovt::fontOctaveLabel());
                g.setColour (ebs::isDark() ? juce::Colour (0x55ffffff) : juce::Colour (0x55000000));
                g.drawText (label, plotArea.getX() + 2, yi - 10, 28, 12,
                            juce::Justification::centredLeft);
                g.setColour (kGrid.brighter (0.15f));
            }

            // Scale note lines
            g.setColour (ebs::scaleLine());
            for (int midi = lowestMidi; midi <= highestMidi; ++midi)
            {
                const int noteInOct = ovtdsp::midiToNoteInOctave (midi);
                if (noteInOct == 0) continue;
                if (! scaleIntervals.contains (noteInOct)) continue;
                const float hz = ovtdsp::midiToHz (static_cast<float> (midi));
                const float y = plotArea.getY() + hzToY (hz, plotArea.getHeight());
                g.drawHorizontalLine (static_cast<int> (y),
                                      static_cast<float> (plotArea.getX()),
                                      static_cast<float> (plotArea.getRight()));
            }
        }

        // Fractional scroll phase (#225): history points are pushed at the
        // editor's 30 Hz rate but painted at presentation rate. Without
        // this, every point jumps a whole sample spacing (about 13 px at
        // full width) 30 times a second - the smeared-rectangle trace.
        // The phase runs 0..1 between pushes, anchored to the actual push
        // stamps, so the trace translates continuously and wraps exactly
        // when a push shifts the history by one sample.
        const double tracePhase = tracePushLastMs >= 0.0
            ? juce::jlimit (0.0, (juce::Time::getMillisecondCounterHiRes() - tracePushLastMs) / tracePushPeriodMs, 1.0)
            : 0.0;

        // Input pitch curve (red)
        if (inputHistory.size() > 1)
        {
            juce::Path p;
            const float dx = static_cast<float> (plotArea.getWidth()) / static_cast<float> (historySize - 1);
            const float shiftX = static_cast<float> (dx * tracePhase);
            float lastY = 0.0f, secondLastY = 0.0f;
            bool haveLast = false, haveSecond = false, segmentOpen = false;
            for (int i = 0; i < inputHistory.size(); ++i)
            {
                const float hz = inputHistory[i];
                if (hz <= 0.0f) { segmentOpen = false; continue; }
                const float y = plotArea.getY() + hzToY (hz, plotArea.getHeight());
                const float x = plotArea.getX() + dx * (historySize - inputHistory.size() + i) - shiftX;
                if (i == 0 || inputHistory[i - 1] <= 0.0f) { p.startNewSubPath (x, y); haveSecond = false; }
                else
                {
                    p.lineTo (x, y);
                    if (haveLast) { secondLastY = lastY; haveSecond = true; }
                }
                lastY = y; haveLast = true; segmentOpen = true;
            }
            if (segmentOpen && haveSecond && tracePhase > 0.0)
                p.lineTo (static_cast<float> (plotArea.getRight()), lastY + (lastY - secondLastY) * static_cast<float> (tracePhase));
            g.setColour (kInputColour);
            g.strokePath (p, juce::PathStrokeType (1.5f));
        }

        // Output pitch curve (green)
        if (outputHistory.size() > 1)
        {
            juce::Path p;
            const float dx = static_cast<float> (plotArea.getWidth()) / static_cast<float> (historySize - 1);
            const float shiftX = static_cast<float> (dx * tracePhase);
            float lastY = 0.0f, secondLastY = 0.0f;
            bool haveLast = false, haveSecond = false, segmentOpen = false;
            for (int i = 0; i < outputHistory.size(); ++i)
            {
                const float hz = outputHistory[i];
                if (hz <= 0.0f) { segmentOpen = false; continue; }
                const float y = plotArea.getY() + hzToY (hz, plotArea.getHeight());
                const float x = plotArea.getX() + dx * (historySize - outputHistory.size() + i) - shiftX;
                if (i == 0 || outputHistory[i - 1] <= 0.0f) { p.startNewSubPath (x, y); haveSecond = false; }
                else
                {
                    p.lineTo (x, y);
                    if (haveLast) { secondLastY = lastY; haveSecond = true; }
                }
                lastY = y; haveLast = true; segmentOpen = true;
            }
            if (segmentOpen && haveSecond && tracePhase > 0.0)
                p.lineTo (static_cast<float> (plotArea.getRight()), lastY + (lastY - secondLastY) * static_cast<float> (tracePhase));
            g.setColour (kOutputColour);
            g.strokePath (p, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

        // Harmony voices (blue) - only when enabled via the Curve Editor menu
        if (showHarmonies)
        {
            const float dx = static_cast<float> (plotArea.getWidth()) / static_cast<float> (historySize - 1);
            for (int v = 0; v < maxHarmonyVoices; ++v)
            {
                const auto& h = harmonyHistory[v];
                if (h.size() <= 1) continue;
                juce::Path p;
                bool hasAny = false;
                bool segmentOpen = false;
                const float shiftX = static_cast<float> (dx * tracePhase);
                float lastY = 0.0f, secondLastY = 0.0f;
                bool haveLast = false, haveSecond = false;
                for (int i = 0; i < h.size(); ++i)
                {
                    const float hz = h[i];
                    const float x = plotArea.getX() + dx * (historySize - h.size() + i) - shiftX;
                    if (hz <= 0.0f) { segmentOpen = false; continue; }
                    const float y = plotArea.getY() + hzToY (hz, plotArea.getHeight());
                    if (! segmentOpen) { p.startNewSubPath (x, y); segmentOpen = true; hasAny = true; haveSecond = false; }
                    else
                    {
                        p.lineTo (x, y);
                        if (haveLast) { secondLastY = lastY; haveSecond = true; }
                    }
                    lastY = y; haveLast = true;
                }
                if (segmentOpen && haveSecond && tracePhase > 0.0)
                    p.lineTo (static_cast<float> (plotArea.getRight()), lastY + (lastY - secondLastY) * static_cast<float> (tracePhase));
                if (hasAny)
                {
                    g.setColour (kHarmonyColour);
                    g.strokePath (p, juce::PathStrokeType (0.8f));
                }
            }
        }

        g.restoreState();

        // === "FOLLOWS MIDI IN" badge (pulsing glow, top-right of plot) ===
        if (midiFollowActive)
        {
            const float pulse = 0.5f + 0.5f * std::sin (juce::Time::getMillisecondCounter() * 0.006f);
            const juce::String midiTxt = ovt::tr (ovt::Keys::kLabelMidiFollowBadge);
            g.setFont (ovt::fontMeter0());
            const int textW = g.getCurrentFont().getStringWidth (midiTxt);
            const int padX = 10;
            const int w = textW + padX * 2;
            const int h = 20;
            const int x = plotArea.getRight() - w - 12;
            const int y = plotArea.getY() + 10;
            const juce::Colour base = juce::Colour (0xffff9800); // amber
            // Outer glow (pulsing)
            g.setColour (base.withAlpha (0.22f + 0.20f * pulse));
            g.fillRoundedRectangle ((float) (x - 4), (float) (y - 4),
                                    (float) (w + 8), (float) (h + 8), 10.0f);
            // Body
            g.setColour (base.withAlpha (0.9f));
            g.fillRoundedRectangle ((float) x, (float) y, (float) w, (float) h, 6.0f);
            // Pulsing border
            g.setColour (juce::Colours::white.withAlpha (0.5f + 0.45f * pulse));
            g.drawRoundedRectangle ((float) x, (float) y, (float) w, (float) h, 6.0f, 1.0f);
            // Text (dark on amber for contrast)
            g.setColour (juce::Colours::black);
            g.drawText (midiTxt, x, y, w, h, juce::Justification::centred);
        }

        // --- Hover cursor (crosshair + Hz/note readout) ---
        if (isMouseOverPlot && hoverHz > 0.0f)
        {
            const int hoverY = plotArea.getY() + static_cast<int> (hzToY (hoverHz, plotArea.getHeight()));
            // Horizontal crosshair line
            g.setColour (juce::Colour (0x44ffffff));
            g.drawHorizontalLine (hoverY,
                                  static_cast<float> (plotArea.getX()),
                                  static_cast<float> (plotArea.getRight()));
            // Readout box
            const juce::String noteName = ovtdsp::hzToNoteName (hoverHz);
            const juce::String hzText = juce::String (static_cast<int> (std::round (hoverHz))) + " Hz";
            const juce::String readout = noteName + "  " + hzText;
            g.setFont (ovt::fontReadout());
            // Round UP + 2px safety margin: getStringWidth truncating cast
            // used to leave the "Hz" suffix clipped with "..." ellipsis.
            const int textW = static_cast<int> (std::ceil (
                juce::GlyphArrangement::getStringWidth (g.getCurrentFont(), readout))) + 2;
            const int boxW = textW + 14;
            const int boxH = 16;
            int boxX = plotArea.getX() + 4;
            int boxY = hoverY - boxH - 4;
            if (boxY < plotArea.getY()) boxY = hoverY + 4;
            // Keep the whole readout inside the plot so the "Hz" suffix is
            // never clipped by the component's right edge.
            boxX = juce::jmin (boxX, plotArea.getRight() - boxW - 2);
            boxX = juce::jmax (boxX, plotArea.getX() + 2);
            g.setColour (juce::Colour (0xcc15151e));
            g.fillRoundedRectangle ((float) boxX, (float) boxY, (float) boxW, (float) boxH, 3.0f);
            g.setColour (juce::Colour (0x661A9AF0));
            g.drawRoundedRectangle ((float) boxX, (float) boxY, (float) boxW, (float) boxH, 3.0f, 0.5f);
            g.setColour (juce::Colours::white);
            g.drawText (readout, boxX + 7, boxY, boxW - 14, boxH,
                        juce::Justification::centredLeft);
        }

        // === Legend + Stats panel (bottom-right of plot area) ===
        {
            const auto panel = legendPanelRect();
            const int padX = 8;
            const int rowH = 13;

            g.setColour (ebs::vizLegendBg().withAlpha (0.85f));
            g.fillRoundedRectangle (panel.toFloat(), 6.0f);
            g.setColour (ebs::panelBorder());
            g.drawRoundedRectangle (panel.toFloat().reduced (0.5f), 6.0f, 1.0f);

            const auto legendFont = ovt::fontLegend();
            const auto hintFont = ovt::fontLegendHint();
            int lx = panel.getX() + padX;
            int ly = panel.getY() + 6;

            // Row 1: colour swatch + label per trace kind, measured so
            // long localized labels (DE/ES) are never clipped by a fixed box.
            g.setFont (legendFont);
            auto drawLegendItem = [&] (const juce::Colour& col, const juce::String& text)
            {
                g.setColour (col);
                g.fillRoundedRectangle ((float) lx, (float) (ly + 5), 10.0f, 3.0f, 1.5f);
                g.drawText (text, lx + 14, ly, 140, rowH, juce::Justification::centredLeft);
                lx += 14 + (int) std::ceil (juce::GlyphArrangement::getStringWidth (legendFont, text)) + 10;
            };
            drawLegendItem (kInputColour, ovt::tr (ovt::Keys::kLegendInput));
            drawLegendItem (kOutputColour, ovt::tr (ovt::Keys::kLegendOutput));
            if (showHarmonies)
                drawLegendItem (kHarmonyColour, ovt::tr (ovt::Keys::kLegendHarmony));
            ly += rowH;

            // Row 2: Shortcut hints
            g.setFont (hintFont);
            g.setColour (juce::Colours::grey.withAlpha (0.7f));
            const juce::String scrollHint = ovt::tr (ovt::Keys::kLegendScrollHint);
            const juce::String zoomHint = ovt::tr (ovt::Keys::kLegendZoomHint);
            g.drawText (scrollHint, panel.getX() + padX, ly, panel.getWidth() - 2 * padX, rowH,
                        juce::Justification::centredLeft);
            const int zoomX = panel.getX() + padX
                + (int) std::ceil (juce::GlyphArrangement::getStringWidth (hintFont, scrollHint)) + 12;
            g.drawText (zoomHint, zoomX, ly, panel.getRight() - padX - zoomX, rowH,
                        juce::Justification::centredLeft);
            ly += rowH;

            // Row 3: Tuning statistics
            const int inTunePct = static_cast<int> (percentInTune);
            const juce::String statsText = juce::String (inTunePct) + "% " + ovt::tr (ovt::Keys::kLegendInTune);
            juce::Colour statsColour;
            if (inTunePct >= 80)      statsColour = juce::Colour (0xff4caf50);
            else if (inTunePct >= 50) statsColour = juce::Colour (0xffffc107);
            else                      statsColour = juce::Colour (0xffff9800);
            g.setColour (statsColour);
            g.drawText (statsText, panel.getX() + padX, ly, 130, rowH, juce::Justification::centredLeft);

            if (centsHistory.size() > 0)
            {
                g.setColour (juce::Colour (0x88ffffff));
                const juce::String avgText = "avg:" + juce::String (static_cast<int> (avgCents)) + "c";
                const int avgX = panel.getX() + padX
                    + (int) std::ceil (juce::GlyphArrangement::getStringWidth (hintFont, statsText)) + 8;
                g.drawText (avgText, avgX, ly, panel.getRight() - padX - avgX, rowH,
                            juce::Justification::centredLeft);
            }
        }
    }

    void PitchVisualizer::resized()
    {
        const int headerH = juce::jmin (50, getHeight() / 4);
        pianoKeyboard.setBounds (0, headerH, 60, getHeight() - headerH);

        // SVG icon buttons: top-right corner of the header.
        // Order: zoom in, zoom out, scroll up, scroll down, reset
        const int btnSize = 20;
        const int btnGap = 3;
        const int totalW = 6 * btnSize + 5 * btnGap;
        int bx = getWidth() - totalW - 8;
        const int by = (headerH - btnSize) / 2;

        autoCenterButton.setBounds(bx, by, btnSize, btnSize); bx += btnSize + btnGap;
        zoomInButton.setBounds    (bx, by, btnSize, btnSize); bx += btnSize + btnGap;
        zoomOutButton.setBounds   (bx, by, btnSize, btnSize); bx += btnSize + btnGap;
        scrollUpButton.setBounds  (bx, by, btnSize, btnSize); bx += btnSize + btnGap;
        scrollDownButton.setBounds(bx, by, btnSize, btnSize); bx += btnSize + btnGap;
        resetViewButton.setBounds (bx, by, btnSize, btnSize);
    }

    void PitchVisualizer::updateStatistics()
    {
        if (centsHistory.size() < 2) return;

        // Calculate average
        float sum = 0.0f;
        for (int i = 0; i < centsHistory.size(); ++i)
            sum += centsHistory[i];
        avgCents = sum / static_cast<float> (centsHistory.size());

        // Calculate standard deviation
        float sumSq = 0.0f;
        for (int i = 0; i < centsHistory.size(); ++i)
        {
            float diff = centsHistory[i] - avgCents;
            sumSq += diff * diff;
        }
        stdDevCents = std::sqrt (sumSq / static_cast<float> (centsHistory.size()));

        // Calculate in-tune percentage (within +/- 15 cents)
        int inTune = 0;
        for (int i = 0; i < centsHistory.size(); ++i)
            if (std::abs (centsHistory[i]) <= 15.0f) ++inTune;
        percentInTune = (centsHistory.size() > 0)
            ? (100.0f * static_cast<float> (inTune) / static_cast<float> (centsHistory.size()))
            : 0.0f;
    }

    void PitchVisualizer::timerCallback()
    {
        // #225 protocol: tick first, then the repaint request it drives.
        scrollMetrics.recordTick();
        if (noteInfo.valid || latestOutputHz > 0.0f)
            scrollWindowSawSignal = true;

        // #225 retune: every smoothing factor below is wall-time based, so
        // the tick cadence no longer changes the feel. Each former per-tick
        // factor f at 30 Hz becomes 1-exp(-dt/tau) with
        // tau = -33.3ms/ln(1-f), exact at 30 Hz by construction:
        // zoom 0.25 -> 116ms, badge 0.20 -> 149ms, pitch smoothing
        // 0.12 -> 261ms, view follow 0.18 -> 168ms.
        const double nowMs = juce::Time::getMillisecondCounterHiRes();
        const double dtSec = timerLastMs >= 0.0
            ? juce::jmin (juce::jmax ((nowMs - timerLastMs) / 1000.0, 0.0), 0.1) : 0.0;
        timerLastMs = nowMs;
        auto approach = [dtSec] (double tauSec)
        {
            return static_cast<float> (1.0 - std::exp (-dtSec / tauSec));
        };

        pianoKeyboard.setCurrentPitches (latestInputHz, latestOutputHz);

        // Track cents for statistics, decimated to the historical 30 Hz
        // push rate so the 300-sample window keeps its ~10 s span at the
        // new tick cadence.
        if (noteInfo.valid && (lastCentsPushMs < 0.0 || nowMs - lastCentsPushMs >= 33.0))
        {
            lastCentsPushMs = nowMs;
            if (centsHistory.size() >= statsWindowSize) centsHistory.remove (0);
            centsHistory.add (noteInfo.cents);
            updateStatistics();
        }

        // Smooth animated zoom/scroll transitions.
        if (animating)
        {
            const float lerp = approach (0.116);
            fMin += (targetFMin - fMin) * lerp;
            fMax += (targetFMax - fMax) * lerp;
            if (std::abs (fMin - targetFMin) < 0.1f && std::abs (fMax - targetFMax) < 0.1f)
            {
                fMin = targetFMin;
                fMax = targetFMax;
                animating = false;
                if (onZoomChanged) onZoomChanged (fMin, fMax);
            }
            pianoKeyboard.setRange (static_cast<int> (ovtdsp::hzToMidiFloat (fMin)),
                                    static_cast<int> (ovtdsp::hzToMidiFloat (fMax)));
        }

        // Animate unified note badge width (single vs split mode).
        {
            const bool showTarget = noteInfo.valid
                                    && noteInfo.targetName != noteInfo.name;
            badgeTargetW = showTarget ? 180.0f : 90.0f;
            badgeTargetSplitX = showTarget ? 90.0f : 90.0f;
            const float bwLerp = approach (0.149);
            badgeAnimW += (badgeTargetW - badgeAnimW) * bwLerp;
            badgeSplitX += (badgeTargetSplitX - badgeSplitX) * bwLerp;
        }

        // Auto-center: keep the output pitch vertically centered.
        // Uses log-space smoothing (matches the semi-log Y-axis) and
        // direct view lerp for fluid, jank-free scrolling.
        if (autoCenter && latestOutputHz > 0.0f)
        {
            // IIR smoothing in log space to absorb vibrato and fast pitch jitter.
            const float targetLogHz = std::log (latestOutputHz);
            const float smoothCoeff = approach (0.261);
            smoothedOutputHz += (targetLogHz - smoothedOutputHz) * smoothCoeff;

            const float halfRangeLog = (std::log (fMax) - std::log (fMin)) / 2.0f;
            const float newMin = std::exp (smoothedOutputHz - halfRangeLog);
            const float newMax = std::exp (smoothedOutputHz + halfRangeLog);

            // Lerp the actual view for fluid movement (matches the zoom animation).
            const float viewLerp = approach (0.168);
            fMin += (newMin - fMin) * viewLerp;
            fMax += (newMax - fMax) * viewLerp;

            // Clamp to safe frequency range.
            if (fMin < 16.35f) { float r = fMax / fMin; fMin = 16.35f; fMax = fMin * r; }
            if (fMax > 8372.0f) { float r = fMax / fMin; fMax = 8372.0f; fMin = fMax / r; }

            // Keep targets in sync so a manual interaction starts from the correct position.
            targetFMin = fMin;
            targetFMax = fMax;
            pianoKeyboard.setRange (static_cast<int> (ovtdsp::hzToMidiFloat (fMin)),
                                    static_cast<int> (ovtdsp::hzToMidiFloat (fMax)));
        }
        else if (autoCenter && latestOutputHz <= 0.0f)
        {
            // Signal lost - keep the last known center position.
            // Do NOT reset smoothedOutputHz; the view stays put until a new
            // note is detected, preventing the scroll-to-bottom on silence.
        }

        scrollMetrics.recordRepaintRequest();
        repaint();

        // One log line per second while a signal is present. The window
        // always resets via takeSnapshot() (read first, then reset); the
        // line is only written for a window that saw signal.
        if (scrollLogWindowStartMs < 0.0)
        {
            scrollLogWindowStartMs = nowMs;
        }
        else if (nowMs - scrollLogWindowStartMs >= 1000.0)
        {
            const auto snapshot = scrollMetrics.takeSnapshot();
            // getPeer() != nullptr: a hidden tab still ticks but paints
            // nothing - logging that window would only record paints/s=0.
            if (scrollWindowSawSignal && getPeer() != nullptr)
                juce::Logger::writeToLog (ovt::scrollMetricsLogLine (*this, "PitchVisualizer", snapshot));
            scrollWindowSawSignal = false;
            scrollLogWindowStartMs = nowMs;
        }
    }

    void PitchVisualizer::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
    {
        // If a pinch (mouseMagnify) is in progress, the trackpad may also emit a
        // smooth scroll from finger translation. Let the pinch own the gesture and
        // ignore the concurrent scroll so zoom and scroll don't fight.
        if (juce::Time::getMillisecondCounter() - lastMagnifyMs < 120)
            return;

        // Auto-center is toggled only from the menu, never by gestures:
        // zoom keeps it (the range changes, recentering follows), while
        // scroll is overridden by it for as long as it is on.
        float scrollAmount = wheel.deltaY;

        if (e.mods.isCtrlDown() || e.mods.isCommandDown())
        {
            float zoomFactor = 1.0f - scrollAmount * 2.0f;
            if (zoomFactor < 0.1f) zoomFactor = 0.1f;
            if (zoomFactor > 10.0f) zoomFactor = 10.0f;

            float centerPitch = std::exp (std::log (fMin) + (std::log (fMax) - std::log (fMin)) * 0.5f);
            float currentRangeCents = 1200.0f * std::log2 (fMax / fMin);
            float newRangeCents = currentRangeCents * zoomFactor;

            if (newRangeCents < 1200.0f) newRangeCents = 1200.0f;
            if (newRangeCents > 1200.0f * 8.0f) newRangeCents = 1200.0f * 8.0f;

            float halfRangeLog = (newRangeCents / 1200.0f) * std::log (2.0f) / 2.0f;
            float centerLog = std::log (centerPitch);

            fMin = targetFMin = std::exp (centerLog - halfRangeLog);
            fMax = targetFMax = std::exp (centerLog + halfRangeLog);
        }
        else
        {
            float currentRangeLog = std::log (fMax / fMin);
            float shiftLog = scrollAmount * currentRangeLog * 0.5f;
            fMin = targetFMin = std::exp (std::log (fMin) + shiftLog);
            fMax = targetFMax = std::exp (std::log (fMax) + shiftLog);
        }

        if (targetFMin < 16.35f) { float r = targetFMax / targetFMin; targetFMin = fMin = 16.35f; targetFMax = fMax = targetFMin * r; }
        if (targetFMax > 8372.0f) { float r = targetFMax / targetFMin; targetFMax = fMax = 8372.0f; targetFMin = fMin = targetFMax / r; }

        // Apply immediately (no animation) so trackpad gestures feel as responsive
        // as the Curve Editor. The animated transition is kept for the toolbar
        // buttons only.
        pianoKeyboard.setRange (static_cast<int> (ovtdsp::hzToMidiFloat (fMin)),
                                static_cast<int> (ovtdsp::hzToMidiFloat (fMax)));
        animating = false;
        if (onZoomChanged) onZoomChanged (fMin, fMax);
        repaint();
    }

    void PitchVisualizer::mouseMagnify (const juce::MouseEvent& e, float scaleFactor)
    {
        lastMagnifyMs = juce::Time::getMillisecondCounter();

        // macOS trackpad pinch: scaleFactor > 1 => pinch out => zoom in (narrower
        // range). Mirrors the Curve Editor's mouseMagnify/applyZoom. Zoom is
        // centred on the pitch under the cursor (or the view centre).
        const int headerH = juce::jmin (50, getHeight() / 4);
        const int pianoW = pianoKeyboard.getWidth() > 0 ? pianoKeyboard.getWidth() : 60;
        const auto plotArea = juce::Rectangle<int> (pianoW, headerH, getWidth() - pianoW, getHeight() - headerH);

        const float anchor = (e.position.y >= plotArea.getY() && e.position.y <= plotArea.getBottom())
                                    ? yToHz (static_cast<float> (e.position.y - plotArea.getY()), plotArea.getHeight())
                                    : std::sqrt (fMin * fMax);

        // Multiplicative zoom: range /= scaleFactor (same convention as the
        // Curve Editor, so pinch-out zooms in).
        float currentRangeCents = 1200.0f * std::log2 (fMax / fMin);
        float newRangeCents = currentRangeCents / juce::jlimit (0.1f, 10.0f, scaleFactor);
        if (newRangeCents < 1200.0f)         newRangeCents = 1200.0f;
        if (newRangeCents > 1200.0f * 8.0f) newRangeCents = 1200.0f * 8.0f;

        const float halfRangeLog = (newRangeCents / 1200.0f) * std::log (2.0f) / 2.0f;
        const float centerLog = std::log (anchor);
        fMin = targetFMin = std::exp (centerLog - halfRangeLog);
        fMax = targetFMax = std::exp (centerLog + halfRangeLog);

        if (targetFMin < 16.35f) { float r = targetFMax / targetFMin; targetFMin = fMin = 16.35f; targetFMax = fMax = targetFMin * r; }
        if (targetFMax > 8372.0f) { float r = targetFMax / targetFMin; targetFMax = fMax = 8372.0f; targetFMin = fMin = targetFMax / r; }

        // Apply immediately (no animation) so the pinch tracks the fingers 1:1,
        // matching the Curve Editor.
        pianoKeyboard.setRange (static_cast<int> (ovtdsp::hzToMidiFloat (fMin)),
                                static_cast<int> (ovtdsp::hzToMidiFloat (fMax)));
        animating = false;
        repaint();
    }

    void PitchVisualizer::scrollUp()
    {
        float currentRangeLog = std::log (fMax / fMin);
        float shiftLog = currentRangeLog * 0.15f;
        targetFMin = std::exp (std::log (fMin) + shiftLog);
        targetFMax = std::exp (std::log (fMax) + shiftLog);
        if (targetFMax > 8372.0f) { float r = targetFMax / targetFMin; targetFMax = 8372.0f; targetFMin = targetFMax / r; }
        animating = true;
    }

    void PitchVisualizer::scrollDown()
    {
        float currentRangeLog = std::log (fMax / fMin);
        float shiftLog = currentRangeLog * 0.15f;
        targetFMin = std::exp (std::log (fMin) - shiftLog);
        targetFMax = std::exp (std::log (fMax) - shiftLog);
        if (targetFMin < 16.35f) { float r = targetFMax / targetFMin; targetFMin = 16.35f; targetFMax = targetFMin * r; }
        animating = true;
    }

    void PitchVisualizer::zoomIn()
    {
        float centerPitch = std::exp (std::log (fMin) + (std::log (fMax) - std::log (fMin)) * 0.5f);
        float currentRangeCents = 1200.0f * std::log2 (fMax / fMin);
        float newRangeCents = currentRangeCents * 0.7f;
        if (newRangeCents < 1200.0f) newRangeCents = 1200.0f;
        float halfRangeLog = (newRangeCents / 1200.0f) * std::log (2.0f) / 2.0f;
        float centerLog = std::log (centerPitch);
        targetFMin = std::exp (centerLog - halfRangeLog);
        targetFMax = std::exp (centerLog + halfRangeLog);
        animating = true;
    }

    void PitchVisualizer::zoomOut()
    {
        float centerPitch = std::exp (std::log (fMin) + (std::log (fMax) - std::log (fMin)) * 0.5f);
        float currentRangeCents = 1200.0f * std::log2 (fMax / fMin);
        float newRangeCents = currentRangeCents * 1.4f;
        if (newRangeCents > 1200.0f * 8.0f) newRangeCents = 1200.0f * 8.0f;
        float halfRangeLog = (newRangeCents / 1200.0f) * std::log (2.0f) / 2.0f;
        float centerLog = std::log (centerPitch);
        targetFMin = std::exp (centerLog - halfRangeLog);
        targetFMax = std::exp (centerLog + halfRangeLog);
        if (targetFMin < 16.35f) { float r = targetFMax / targetFMin; targetFMin = 16.35f; targetFMax = targetFMin * r; }
        if (targetFMax > 8372.0f) { float r = targetFMax / targetFMin; targetFMax = 8372.0f; targetFMin = targetFMax / r; }
        animating = true;
    }

    void PitchVisualizer::resetView()
    {
        targetFMin = kDefaultFMin;
        targetFMax = kDefaultFMax;
        animating = true;
    }

    void PitchVisualizer::setAutoCenter (bool enabled)
    {
        autoCenter = enabled;
        autoCenterButton.setToggleState (enabled, juce::dontSendNotification);
        if (enabled && latestOutputHz > 0.0f)
        {
            // Seed the smoothed value with the current pitch (log space).
            smoothedOutputHz = std::log (latestOutputHz);
            const float halfRangeLog = (std::log (fMax) - std::log (fMin)) / 2.0f;
            targetFMin = std::exp (smoothedOutputHz - halfRangeLog);
            targetFMax = std::exp (smoothedOutputHz + halfRangeLog);
            animating = true;
        }
    }

    void PitchVisualizer::setZoomRange (float newFMin, float newFMax)
    {
        fMin = targetFMin = juce::jmax (16.0f, newFMin);
        fMax = targetFMax = juce::jmin (8372.0f, newFMax);
        if (fMin >= fMax) { fMin = targetFMin = 50.0f; fMax = targetFMax = 1500.0f; }
        pianoKeyboard.setRange (static_cast<int> (ovtdsp::hzToMidiFloat (fMin)),
                                static_cast<int> (ovtdsp::hzToMidiFloat (fMax)));
    }

    void PitchVisualizer::mouseDown (const juce::MouseEvent& event)
    {
        if (event.mods.isRightButtonDown())
        {
            if (onRightClick)
                onRightClick();
            return;
        }
        Component::mouseDown (event);
    }

    bool PitchVisualizer::exportAsImage (const juce::File& filePath)
    {
        // Render the component to a high-quality image at 2x resolution.
        const int scale = 2;
        const int w = getWidth() * scale;
        const int h = getHeight() * scale;
        if (w <= 0 || h <= 0) return false;

        // Create an opaque image (no alpha) to avoid transparency issues
        juce::Image image (juce::Image::RGB, w, h, true);
        {
            juce::Graphics g (image);
            g.addTransform (juce::AffineTransform::scale ((float) scale));
            paint (g);
        }

        juce::PNGImageFormat png;
        juce::FileOutputStream stream (filePath);
        if (stream.failedToOpen()) return false;
        return png.writeImageToStream (image, stream);
    }
}



