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
