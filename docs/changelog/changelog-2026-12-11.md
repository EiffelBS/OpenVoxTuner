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
