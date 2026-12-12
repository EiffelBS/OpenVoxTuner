// ScrollMetricsLog.h
// OpenVoxTuner DSP module
// Copyright (C) 2026 EiffelBS. Licensed under AGPLv3.

// Shared log-line formatting for the #225 ScrollMetrics protocol: one line
// per second while a surface is active, carrying the display cadence and the
// rendering engine alongside the ebs::ScrollMetrics numbers, so a paints/s
// figure is never read without its presentation quantum (same contract as
// the eiffelbs-ui ScrollBench CSV row). The display-rate query is the
// bench's platform code; JUCE's Displays::Display::verticalFrequencyHz is
// Linux-only today.

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <eiffelbs/ScrollMetrics.h>

#if JUCE_WINDOWS
 // DEVMODEW / EnumDisplaySettingsW below; JUCE does not pull <windows.h>
 // into consumer TUs. NOMINMAX is defined by the targets that include this
 // header today, but keep the min/max macros out either way.
 #ifndef NOMINMAX
  #define NOMINMAX
  #include <windows.h>
  #undef NOMINMAX
 #else
  #include <windows.h>
 #endif
#endif

#if JUCE_MAC
 // CGMainDisplayID / CGDisplayCopyDisplayMode below; JUCE does not pull
 // CoreGraphics into consumer TUs.
 #include <CoreGraphics/CoreGraphics.h>
#endif

namespace ovt
{
    /** Vertical refresh rate of the main display, 0 when unavailable. */
    inline double displayRefreshHz()
    {
    #if JUCE_WINDOWS
        DEVMODEW dm{};
        dm.dmSize = sizeof (dm);
        return EnumDisplaySettingsW (nullptr, ENUM_CURRENT_SETTINGS, &dm)
            ? (double) dm.dmDisplayFrequency : 0.0;
    #elif JUCE_MAC
        if (auto* mode = CGDisplayCopyDisplayMode (CGMainDisplayID()))
        {
            const double hz = CGDisplayModeGetRefreshRate (mode);
            CGDisplayModeRelease (mode);
            return hz;
        }
        return 0.0;
    #else
        return 0.0;
    #endif
    }

    /** One protocol log line: surface, display cadence, rendering engine,
        then the snapshot numbers. `owner` only supplies the peer (engine);
        it may have none (tests), which reads engine=-1. */
    inline juce::String scrollMetricsLogLine (const juce::Component& owner,
                                               const char* surface,
                                               const ebs::ScrollMetrics::Snapshot& snapshot)
    {
        int engineIndex = -1;
        if (auto* peer = owner.getPeer())
            engineIndex = peer->getCurrentRenderingEngine();

        const juce::String label = "[OVT-SCROLL] " + juce::String (surface)
                                 + " displayHz=" + juce::String (displayRefreshHz(), 1)
                                 + " engine=" + juce::String (engineIndex);
        return snapshot.toLogLine (label);
    }
}
