# Changelog 2026-12-11

## Maintenance — eiffelbs-ui pin raised to v0.93.10 (DSH idea #225, step 1)

### Context
- DSH idea #225 ("Fluidité des éditeurs OpenVoxTuner : protocole ScrollMetrics et tick cadencé présentation") starts with pinning eiffelbs-ui >= v0.93.7, the version that ships `ebs::ScrollMetrics` and `tests/ScrollBench.cpp`.
- OVT pin was `v0.17.7`. The range `v0.17.7..v0.93.10` is 154 commits, mostly additive (new headers/components), with exactly one hard rename (`IconButton::Shape::wand` -> `::menu`, v0.84.0) and one visual change (frames paint `bgCard` instead of `bgPanel`). Verified on the remote before bumping: `main` and tags `v0.93.7`..`v0.93.10` present on GitHub, SHAs matching the local checkout.
- Pre-bump proof build against a v0.93.10 checkout: `OpenVoxTuner_Standalone` failed on that single line only (`PluginEditor.h:562`, C2838/C2065 + C2280 cascade); `OpenVoxTunerTests` built and passed 234/234, `OpenVoxKey_VST3` built clean.

### Changes
- `CMakeLists.txt`: `GIT_TAG v0.17.7` -> `v0.93.10`; the ratchet comment above the pin now records the rename, the `bgCard` frame surface and the umbrella's transitive `juce_audio_utils` include (both plugin targets already link it and define `NOMINMAX`; the tests target needs no change, measured).
- `Source/PluginEditor.h`: `optionsButton` shape `wand` -> `menu` (glyph and pixels untouched upstream).
- Local build cache only (not in the repo): cleared `FETCHCONTENT_SOURCE_DIR_EIFFELBS-UI` in `build/CMakeCache.txt` so the pin is authoritative again; `_deps` now resolves to v0.93.10 with `ScrollMetrics.h` present.

### Verification
- `OpenVoxTuner_Standalone` Release rebuild: 0 errors, fresh link.
- `OpenVoxTunerTests`: built, **234 OK / 0 FAILED**.
- `OpenVoxKey_VST3`: built clean.
- Standalone captures before/after (same `tools/capture_reverb_frame.ps1` parameters, 2600x2600): pixel-identical on the captured region (`maxDiff 0`, 0% pixels changed). In this environment the standalone window is DPI-cropped, so the bottom frame row is outside the captured field both before and after; the frame surface change (`bgPanel` -> `bgCard`, neutral border) is proven by the upstream diff; human visual pass done in the standalone on 2026-12-11: bottom-row frames read correctly on the new surface.

### Notes
- No OVT source consumes `ebs::ScrollMetrics` yet; instrumentation of the pitch-editor surfaces is the next step of #225, not part of this bump.
- Upstream debt worth reporting: the eiffelbs-ui umbrella comment still says the audio widgets are excluded on purpose, yet `OutputFrame.h`/`WaveformRegionSelector.h` (which include `Waveform.h` -> `juce_audio_utils`) are in the umbrella, so every consumer TU compiles `juce_audio_utils`. Harmless for OVT today (measured), fragile for leaner consumers.

## #225 steps 2-3 - ScrollMetrics instrumentation, bench matrix, CurveEditor tick-ahead

### Changes
- Source/ui/ScrollMetricsLog.h (new): shared [OVT-SCROLL] log-line builder - display cadence (bench-style platform query; JUCE verticalFrequencyHz is Linux-only) + rendering-engine index + ebs::ScrollMetrics snapshot numbers.
- PitchCurveEditor and PitchVisualizer: ebs::ScrollMetrics member + getScrollMetrics(); PaintScope bracketing paint(); recordTick()/recordRepaintRequest() in the timer driver; one takeSnapshot() log line per second while active and visible (read-before-reset; a hidden tab ticks but paints nothing, and its first-session logs showed exactly that paints/s=0 noise, hence the peer gate).
- PitchCurveEditor: timer request 30 -> 120 Hz, and paint-time playhead extrapolation - rate measured between successive setPlayheadTime calls (seek resyncs to 0, loop wrap keeps the rate, paused measures 0), 50 ms horizon cap (Waveform precedent). The parent editor still feeds the playhead at 30 Hz with an already-interpolated transport time; extrapolation is what makes the painted line glide between those updates.
- PitchVisualizer: deliberately stays at 30 Hz. Its per-tick lerp coefficients (zoom 0.25, badge 0.20, auto-center 0.18) and per-tick cents-history push are cadence-coupled; raising the request without retuning would change the smoothing time constants. Instrumentation now quantifies it in situ; a retune is a separate visually-validated change.

### Verification
- ScrollBench matrix on this machine (144 Hz display, Direct2D default): centre 30 Hz -> 21.4 paints/s (gap p50 48.6 ms); centre 120 Hz -> 63.9 paints/s (gap p50 13.9 ms); GDI at 120 Hz -> 63.8 paints/s (same cadence, paint 0.20 ms vs 0.03 ms); page 30/120 -> 21.3 / 63.6; viewport 120 -> 64.0 paints/s (paint 0.14 ms). Paint cost and engine never cap cadence; in the bench process the ceiling is the Windows message-timer granularity (~64 Hz).
- In-situ (standalone FORCE_LOG build, human-driven Play, log file read back): the standalone is an audio app (1 ms timer period), so delivery is true - PitchVisualizer at 30 Hz request: ticks = paints = 29.7/s, paintMs avg 0.21 / p95 0.31, gap avg 33.5 ms, request-to-paint avg 3.5 ms / p95 6.8 ms (one vsync at 144 Hz). PitchCurveEditor visible at 120 Hz request: ticks ~112/s, paints ~117/s, paintMs avg 0.19 / p95 0.28, gap avg 8.5 ms / p95 13.9 ms, request-to-paint avg 3.4 ms / p95 6.6 ms. Hidden-tab windows confirm the peer-gate rationale (CurveEditor still ticks ~113/s hidden, painting 0/s).
- Rebuilds: Standalone 0 errors, tests 234 OK / 0 FAILED.

### Notes
- Remaining #225 items: PitchVisualizer cadence retune (above), pixel-aligned ruler/scroll text only if shimmer is observed during scroll (the playhead line itself is drawn at integer x), snapshot caching only if a future paint profile shows per-paint copies (current paintMs ~0.2 ms says no), and the macOS verification pass (step 4).

## #225 zoom-jerk follow-up - follow at paint cadence, smoothed rate, alpha-beta anchor, 240 Hz request

Human visual verdict after UI.26: smooth when zoomed far out, jerky at normal/zoomed views; at 2 measures the red playhead read as a smeared rectangle. Adjudicated by measurement, three stacked causes, none of them paint cost or cadence:

1. The auto-scroll follow lerp ran inside setPlayheadTime, i.e. at the parent editor 30 Hz feed rate - the window moved in 33 ms steps (invisible at low px/s, plainly jerky zoomed in). The follow now runs in PitchCurveEditor own timerCallback at its tick cadence, with a wall-time factor (0.15 per 33 ms feed == 203 ms time constant, same feel).
2. The JUCE standalone PlayHead reports isPlaying=false while its position advances (measured: 12498 feeds, playing=0 throughout), which pinned the extrapolation rate at 0 - the playhead never extrapolated in standalone. Rate acceptance is now based on observed advance (a paused transport feeds a constant position and measures rate 0), with the Waveform-style EMA (alpha 0.125) retained.
3. The standalone feed is block-quantised (transportTime advances per audio block, about 0.02 beat steps), which at a 1-measure window is about 5 px of left/right smear. The painted position now comes from an alpha-beta anchor: predict at the smoothed rate, pull 15% toward the feed value, snap on seek/wrap (median anchor error 0.005 beat measured).

Plus: the tick request goes 120 -> 240 Hz. In situ a 120 Hz request delivered ~113 ticks/s against a 144 Hz display, so presentations were skipped (inter-paint gap p95 = 2 vsyncs, uneven motion steps); at 240 Hz the peer grants paints at vsync - measured 144 paints/s, gap p95 7.1 ms. The playhead line is now drawn with fractional coverage (two straddled pixels split by alpha, the Waveform v0.93.8 pattern) instead of an integer-snapped 1 px line.

Human verdict after the fixes: single clean line at 2 measures; fluid at 1 measure / 60 bpm; a slight residual remains at 1 measure / 120 bpm, where the line travels about 950 px/s (6.6 px per 144 Hz frame) - that remainder is sample-and-hold LCD persistence, the physical floor for a 1 px line at that velocity, not a cadence defect (paints measured even at 144/s). Temporary feed diagnostic logging used for the adjudication was removed before commit. Standalone rebuild 0 errors, tests 234 OK / 0 FAILED.

Post-commit human validation (same day): beneficial side effect - the sung-voice trace (red horizontal pitch line) now moves with much smoother curves, because the even 144/s presentation pacing applies to everything the surface paints, not only the playhead. Window moved to 60/100 Hz displays: no anomaly observed - the peer caps paints at the display rate and the 240 Hz request simply keeps a fresh sample ready for every vsync at any refresh rate.

## #225 Visualizer retune - wall-time smoothing, 240 Hz request, fractional trace scroll (UI.28)

PitchVisualizer stayed at 30 Hz through UI.26/UI.27 because its smoothing factors and cents-history push were per-tick. Retuned by measurement, cadence-independent now:

- Every lerp factor converted to wall time (1-exp(-dt/tau), tau derived to be exact at 30 Hz: zoom 0.25 -> 116 ms, badge 0.20 -> 149 ms, pitch smoothing 0.12 -> 261 ms, view follow 0.18 -> 168 ms), dt clamped to 100 ms. Timer request 30 -> 240 Hz like the CurveEditor; the peer caps paints at the display rate.
- Cents-history pushes decimated to the historical 30 Hz (33 ms gate on push stamps), so the 300-sample statistics window keeps its ~10 s span.
- Fractional trace scroll: history points are pushed at the editor 30 Hz rate (about 13 px apart at full width) but painted at presentation rate, so the sung/harmony lines translated in 13 px jumps 30 times a second - the same smeared-rectangle defect as the playhead. Pushes now stamp their time (period EMA), and paint shifts all three traces by the fractional phase between pushes, extrapolating the last segment to the right edge. Human verdict after the fix: sung and harmony lines sharp during scroll; auto-center feel unchanged (same time constants).
- Measured in situ (144 Hz): ticks ~203/s, paints ~142/s, gaps even (avg 7.0 ms, p95 7.2 ms), paintMs median 0.22 / p95 0.32 (interaction seconds up to 2.8 ms p95, inside the frame budget).
- Known residual, by design: the piano strip quantises to integer semitone rows (PianoKeyboard range is int midi), so during fractional view drift the strip stays put then jumps a key row - the trace and grid, drawn from continuous fMin/fMax, glide smoothly. Fractional strip rendering would touch the shared component and both editors pitch mapping; separate chantier if wanted.

### Vertical glide follow-up (UI.29)
- Human verdict on UI.28: traces sharp, but the whole visualizer image (grid included) still stepped vertically during auto-center. Root cause: hzToY/yToHz read the piano strip integer midi bounds, anchoring grid and traces to whole semitones while fMin/fMax drifted fractionally - the entire image jumped a key row at each crossing. hzToY/yToHz now use the continuous float range from fMin/fMax; which grid lines exist still iterates integer midis, their positions come from hzToY. The piano strip keeps its integer-row quantisation by design (only its boundary crossings step). Human verdict after the fix: perfect, main image continuous during auto-center.

## #225 waveform animation - Spectral cache + push-phase interpolation (UI.30)

The waveform overlay (Spectral by default) recomputed a 512-point FFT and ~1900 pow() calls on every paint, although the underlying block only changes at the 30 Hz editor pushes - and presented at 144 Hz, the spectrum and the Line/Mirror shapes jumped wholesale every 33 ms. Fixes, shared helper in OVTTheme.h:

- SpectralCache per surface: FFT magnitudes (per bin, dB-normalised) and log-map bar bin-edges are recomputed only when waveformTotalWritten changes; successive spectra are interpolated by the push phase (stamps + period EMA, same machinery as the trace phase), so bars morph continuously between pushes.
- Line/Mirror: each surface retains the previous block; paint blends previous->current samples by the same phase (falling back to current-only when sizes differ). Mirror keeps its rounded-bar rendering unchanged.

Human verdict: fluidity very good in all modes. Measured in situ before the change, Spectral paint sat inside a ~0.2 ms total paint budget at 144 paints/s, so this is an animation-quality fix first and a CPU saving second (FFT+pow work now happens at push rate, not paint rate). Tests 234 OK / 0 FAILED.

## #225 Spectral look - continuous EQ-analyser curve (UI.31)

Human verdict in between: fluidity very good, but the Spectral bands read as big grey rectangles (see UI.30 capture) - then still not smooth/continuous after a first spline pass. Root cause: 512-point FFT (256 bins) stretched over ~950 log-mapped bars, so whole bar ranges shared one bin (plateaus) and jumped to the next; the rectangular window's leakage from the strong fundamental made it worse. Standard analyser fixes applied in drawSpectralOverlay:

- FFT 2048 -> 4096 samples (ring buffers raised to 4096 in both surfaces; spectrum appears after ~93 ms of audio at 44.1 kHz), Hann-windowed with coherent-gain compensation so levels stay comparable.
- Fractional bin sampling: each bar samples the smoothed (1-2-1 kernel, dB domain) magnitudes at its exact fractional bin position by linear interpolation, instead of a max over an integer bin range - the curve now varies continuously even where bins are sparse (low end).
- Catmull-Rom spline through the bar points instead of a stepped polyline.
- Fill/cap: an accent-tinted gradient was tried first and reverted on human verdict - light grey (0x33 -> 0x10 gradient, 0x66 1 px cap) kept deliberately: the spectrum is a bonus layer, the sung/tuned/harmony lines over it carry the information.

Human verdict: perfect - continuous curve end to end, discreet behind the traces. Standalone rebuild 0 errors, tests 234 OK / 0 FAILED.

## Legend panel redesign (UI.38)

The bottom-right legend inset was rebuilt from fixed 160x68 geometry with squeezed fixed-width label boxes (long localized labels clipped) to a measured layout: panel width adapts to the widest of the three rows (colour swatches + labels, mouse hints, tuning statistics), hairline border, round corners. Geometry is computed once in legendPanelRect() shared by paint() and the tour anchor (getLegendPanelRect), so the Live tour legend step still lands exactly on the panel. Human verdict: clean and readable. Tests 234 OK / 0 FAILED.

## Tour refinements + delay ducking (UI.36)

- Harmony tour, Gain Match step: the 1/sqrt(1+N) formula removed from all six locales - no maths in user-facing tour text (human feedback).
- Live tour meter step re-anchored: it highlighted the LIMITER output meter, which is unrelated; it now spotlights the visualizer header strip (sung/corrected note badge + cents deviation) via the new PitchVisualizer::getHeaderStripRect() and GuidedTour targetSubRect (eiffelbs-ui v0.93.12).
- Onboarding tour gains a final step anchored on the gear menuButton, pointing to the Advanced guides submenu.
- Ducking extended to the tempo delay: the shared-room ducker gain (keyed by the pre-effects corrected lead, so echoes still cannot retrigger it) now also scales the delay wet mix per block. Depth 0 leaves behaviour unchanged. Human verdict: echoes duck under the sung voice and bloom between phrases; all tour refinements confirmed. Tests 234 OK / 0 FAILED.

## Auto-center toggle button + note badge redesign (UI.37)

- New crosshair toggle button at the left of the visualizer header zoom cluster (DrawableButton, focus glyph, accent background when on). It is the third writer of the auto-center state alongside the menu and the parameter restore, and setAutoCenter drives its visual state so all three can never disagree; clicking it writes ui_auto_center through a new onAutoCenterChanged callback (same write as the menu item). New tooltip key in six locales. The tuning-meter clamp in paint() now reserves six header buttons.
- Note badge redesigned: the saturated red/green fills (which clashed with the design system) are replaced by one dark theme chip (bgPanel, panelBorder hairline, green-tinted border when in tune) with the sung note in brightened input pink and the corrected target in output green, a hairline divider at the animated split - the same colour language as the traces and legend. The sung-note text is brightened (kInputColour.brighter(0.45)) after human feedback that the trace-tuned pink read dim as text on the dark chip. Human verdict: much better; brightened false-note text confirmed readable.

Standalone rebuild 0 errors, tests 234 OK / 0 FAILED.

Header polish (same round): the vizHeaderAccent separator line under the visualizer header strip and the "0" label under the LED meter centre segment were removed on human request (a lone blue line on top with none below or at the sides had no reason to exist; the mini glyph under the meter read as a stray mark). Both were pre-existing design elements, not regressions from the badge work.

## Auto-center toggled by the menu only (UI.32)

Human decision after UI.28: auto-center activation must come from the wrench menu only, never from a gesture. Removed the six internal autoCenter=false sites (mouse wheel, zoom in/out buttons, scroll up/down buttons, reset view); setAutoCenter (menu toggle + APVTS restore at editor creation) is now the only writer. Consequences: zoom (wheel/pinch/buttons) changes the range while recentering keeps following the pitch - exactly what pinch already did; manual scroll is overridden while auto-center is on; the ui_auto_center parameter (default 0 = off, AudioParameterInt in PluginParameters.cpp) can no longer diverge from the internal state across editor reopen. Human verdict: correct behaviour. Tests 234 OK / 0 FAILED.

## Badge mojibake fix + auto-center default on (UI.33)

- Tessitura badge showed CJK garbage after "Detected:" (e.g. a Bass suggestion). Cause: juce::String::formatted routes through _vsnwprintf on Windows, where %s expects a wchar_t* - the UTF-8 register name (CharPointer) was read as UTF-16LE, producing unrelated CJK codepoints from the raw bytes. It was the only formatted() call in the codebase. Replaced with a direct String::replace of the %s placeholder (all six locales use %s). Human verdict: badge readable again ("Detected: Bass (E2-E4)").
- ui_auto_center default 0 -> 1: fresh sessions now start with the pitch-following view; the menu remains the only toggle (UI.32) and existing saved states keep their persisted value. Tests 234 OK / 0 FAILED.

## Advanced guides: A/B & morph, effects & sends, advanced tuning (UI.35)

Three more tours on the same GuidedTour framework, replayable any time from gear menu > Interface > Advanced guides (submenu):

- A/B and morph (3 steps): slots A/B (click to compare, leaving slot auto-saves; right-click stores explicitly), morph slider crossfade (automatable).
- Effects and sends (4 steps): chain overview anchored on the gate (folded-visible), saturation and tempo delay (tour expands the Effects frame), reverb sends (tour expands the Reverb frame). Frame fold states are saved at tour start and restored on finish/skip.
- Advanced tuning (3 steps): Speed/Amount intro, Humanize (0-50 cents random fluctuations, default 10), Vibrato Preserve (0% flattens vibrato, 100% corrects against the smoothed centre, default 20%). The tour expands the Correction frame for the advanced steps; the deprecated hidden FlexTune/Attack controls are not shown.

Human verdict: all three guides work well. Tests 234 OK / 0 FAILED.

## #136 first-launch guided tour (UI.34)

New ebs::GuidedTour in eiffelbs-ui v0.93.11 (generic spotlight overlay: dimmed surface, hole anchored on a caller component that stays interactive, caller-supplied strings, Back/Next/Finish/Skip, onStepChanged for host tab switches; smoke-tested there). OVT wiring:

- tourSeen persistence in the processor state (getTourSeen/setTourSeen + tourSeen XML attribute, mirroring advancedExpanded); absent reads as not-seen, so the tour plays once after this update for existing users too.
- Trigger: first editor timer tick when tourSeen is absent, with NO playback gate (human decision overriding the card risk note: an autotune plugin transport is normally playing, and the tour is non-blocking - hole clicks pass through, Skip always available). The first attempt with a callAsync + stopped-transport gate never fired in standalone (transport restored playing); the tick check is unconditional.
- Menu replay: "Guided tour" in the gear Interface submenu, beside Keyboard Shortcuts; finishing or skipping marks tourSeen.
- Five anchored steps: Live/Curve tab switch, key+scale, Speed/Amount (+ correction character switch mentioned), Harmony power + 22 types, Curve Editor tab (auto-switch) + MIDI/audio file import (both implemented in the editor - the card risk about a non-existent audio import is outdated).
- i18n: 15 new keys in all six locales; a language switch mid-tour rebuilds the step strings in place.

Human verdict: auto-start confirmed on a fresh state; menu replay confirmed. Tests 234 OK / 0 FAILED.

## Output limiter attack clicks - gain lookahead window + smoothed attack

Human report: scratching/clicking artefacts whenever the level reached or exceeded the limiter ceiling (red zone), although the limiter is supposed to handle overages cleanly. Root cause measured in code: the attack was instantaneous - the gain stepped on the very crest sample, a gain discontinuity = click on every loud transient (the 8-sample FIR lookahead only aligned the step with the crest, it did not smooth it).

- Gain lookahead window: detector peaks are stored by emission time and the applied gain for an emitted sample is the minimum target over the next 64 samples, so the gain reduction is fully in place before the crest sounds. Total declared latency 8 (FIR) + 64 (gain lookahead) = 72 samples, reported through setLatencySamples as before.
- Smoothed gain (tau = 4 samples attack, existing 120 ms release; state kept in double so the release cannot stall below unity in float rounding - caught by the silence-decay test). The envelope follower is kept for meter reporting; the release floor also comes from it, so low-frequency material no longer pumps the gain back up between cycles.
- Safety margin 0.975 -> 0.88 (closing target -2.11 dBFS, under the soft-clip knee): with the now-constant steady gain, the soft clip's harmonics reconstructed +0.71 dB over the ceiling in the true-peak estimator; the margin absorbs that residual and steady material now passes the clip transparently.
- Tests: new regression asserting no per-sample gain step under an instantaneous attack may have (Test 6b, implied-gain step < 0.12 vs ~0.38 before); steady-state gain exactness re-asserted after settling (Test 11 rewritten); latency invariant updated to filter delay + gain lookahead (TruePeak Test 17). Full suite 235 OK / 0 FAILED. Human verdict: artefacts gone at the ceiling, limiting still catches peaks.