// OVTLanguages.h
// OpenVoxTuner DSP module
// Copyright (C) 2026 EiffelBS. Licensed under AGPLv3.



#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <unordered_map>

namespace ovt
{
    /** Supported languages. */
    enum class Language { English, French, German, Spanish, Japanese, Chinese };

    /** Get/set the current active language. */
    inline Language& currentLanguage()
    {
        static Language lang = Language::English;
        return lang;
    }

    /** Get the current language code (e.g. "en", "fr"). */
    inline juce::String currentLangCode()
    {
        switch (currentLanguage())
        {
            case Language::English: return "en";
            case Language::French:  return "fr";
            case Language::German:  return "de";
            case Language::Spanish: return "es";
            case Language::Japanese:return "ja";
            case Language::Chinese: return "zh";
        }
        return "en";
    }

    /** Translation key constants. */
    namespace Keys
    {
        // Menu keys
        static const char* kMenuTheme          = "menu.theme";
        static const char* kMenuDarkTheme      = "menu.dark_theme";
        static const char* kMenuLightTheme     = "menu.light_theme";
        static const char* kMenuLanguage       = "menu.language";
        static const char* kMenuLatency        = "menu.latency";
        static const char* kMenuMidiOut        = "menu.midi_out";
        static const char* kMenuMidiTarget     = "menu.midi_target";
        static const char* kMenuTuningType     = "menu.tuning_type";
        static const char* kMenuModern         = "menu.modern";
        static const char* kMenuTransparent    = "menu.transparent";
        static const char* kMenuPitchDetection = "menu.pitch_detection";
        static const char* kMenuCheckUpdates   = "menu.check_updates";
        static const char* kMenuResetDefault   = "menu.reset_default";
        static const char* kMenuBypass         = "menu.bypass";
        static const char* kMenuExportImage    = "menu.export_image";
        static const char* kMenuAudioMidiSetup = "menu.audio_midi_setup";
        static const char* kMenuInterface     = "menu.interface";
        static const char* kMenuAdvanced      = "menu.advanced";
        static const char* kMenuLowLatency     = "menu.low_latency";
        static const char* kMenuQuality        = "menu.quality";
        static const char* kMenuSafe           = "menu.safe";
        static const char* kMenuDirectMonitoring = "menu.direct_monitoring";
        // Three exposed latency modes (the old 12 ms entry is gone; the parameter
        // keeps four values for state compatibility).
        static const char* kMenuLatencyFast     = "menu.latency_fast";
        static const char* kMenuLatencyStandard = "menu.latency_standard";
        static const char* kMenuLatencyHigh     = "menu.latency_high_quality";
        static const char* kMenuYinActive      = "menu.yin_active";
        static const char* kMenuShowWaveform   = "menu.show_waveform";
        static const char* kMenuWaveformDisplay = "menu.waveform_display";
        static const char* kMenuWaveformLine   = "menu.waveform_line";
        static const char* kMenuWaveformMirror = "menu.waveform_mirror";
        static const char* kMenuWaveformSpectral = "menu.waveform_spectral";
        static const char* kMenuMidiLearn      = "menu.midi_learn";
        static const char* kMenuChordDetection = "menu.chord_detection";
        static const char* kMenuKeyboardShortcuts = "menu.keyboard_shortcuts";
        static const char* kMenuGuidedTour       = "menu.guided_tour";
        static const char* kTourBack             = "tour.back";
        static const char* kTourNext             = "tour.next";
        static const char* kTourFinish           = "tour.finish";
        static const char* kTourSkip             = "tour.skip";
        static const char* kTourStep1Title       = "tour.step1_title";
        static const char* kTourStep1Body        = "tour.step1_body";
        static const char* kTourStep2Title       = "tour.step2_title";
        static const char* kTourStep2Body        = "tour.step2_body";
        static const char* kTourStep3Title       = "tour.step3_title";
        static const char* kTourStep3Body        = "tour.step3_body";
        static const char* kTourStep4Title       = "tour.step4_title";
        static const char* kTourStep4Body        = "tour.step4_body";
        static const char* kTourStep5Title       = "tour.step5_title";
        static const char* kTourStep5Body        = "tour.step5_body";
        static const char* kMenuConfirmReset   = "menu.confirm_reset";
        static const char* kMenuCancel         = "menu.cancel";
        static const char* kMenuDebugWindow    = "menu.debug_window";
        static const char* kMenuMorphSetSource = "menu.morph_set_source";
        static const char* kMenuMorphSetTargetA = "menu.morph_set_target_a";
        static const char* kMenuMorphSetTargetB = "menu.morph_set_target_b";
        static const char* kMenuMorphAtoB      = "menu.morph_a_to_b";
        static const char* kMenuMorphUndo      = "menu.morph_undo";
        static const char* kMenuMorphReset     = "menu.morph_reset";
        static const char* kMenuSavePresetAs   = "menu.save_preset_as";
        static const char* kMenuDeletePreset   = "menu.delete_preset";
        static const char* kMenuFactory        = "menu.factory";
        static const char* kMenuCustom         = "menu.custom";
        static const char* kMenuCleanCurves    = "menu.clean_curves";
        static const char* kMenuResetPlayhead  = "menu.reset_playhead";
        static const char* kMenuCurvePresets   = "menu.curve_presets";
        static const char* kMenuPresetGallery  = "menu.preset_gallery";
        static const char* kMenuAutoScroll     = "menu.auto_scroll";
        static const char* kMenuShowInputTrace = "menu.show_input_trace";
        static const char* kMenuShowHarmoniesTrace = "menu.show_harmonies_trace";
        static const char* kMenuLoopPlayhead   = "menu.loop_playhead";
        static const char* kMenuImportMidi    = "menu.import_midi";
        static const char* kMenuTooltipDelay   = "menu.tooltip_delay";

        // MIDI Import dialog keys
        static const char* kMidiDialogTitle    = "midi.dialog_title";
        static const char* kMidiErrorCannotOpen = "midi.error_cannot_open";
        static const char* kMidiErrorInvalid   = "midi.error_invalid_format";
        static const char* kMidiErrorTooFew    = "midi.error_too_few_notes";
        static const char* kMidiErrorWrongTab  = "midi.error_wrong_tab";
        static const char* kMidiStrategy       = "midi.strategy";
        static const char* kMidiChannel        = "midi.channel";
        static const char* kMidiStrategyHighest = "midi.strategy_highest";
        static const char* kMidiStrategyLowest  = "midi.strategy_lowest";
        static const char* kMidiStrategyLoudest = "midi.strategy_loudest";
        static const char* kMidiStrategyChannel = "midi.strategy_channel";
        static const char* kMidiBtnImport      = "midi.btn_import";

        // Audio Import keys (same delivery path as the MIDI import above).
        // Placed here rather than split between the menu group and the dialog
        // groups so the whole audio-import surface is readable in one place.
        static const char* kMenuImportAudio    = "menu.import_audio";
        static const char* kAudioDialogTitle   = "audio.dialog_title";
        static const char* kAudioErrorWrongTab = "audio.error_wrong_tab";
        static const char* kAudioErrorNoNotes  = "audio.error_no_notes";
        static const char* kAudioErrorTooFew   = "audio.error_too_few_notes";
        static const char* kAudioDuration      = "audio.duration";
        static const char* kAudioSampleRate    = "audio.sample_rate";
        static const char* kAudioChannels      = "audio.channels";
        static const char* kAudioNotesDetected = "audio.notes_detected";
        static const char* kAudioSnapToScale   = "audio.snap_to_scale";
        static const char* kAudioFormatsHint   = "audio.formats_hint";
        static const char* kAudioBtnImport     = "audio.btn_import";
        static const char* kLabelTooltipDelaySlow   = "label.tooltip_delay_slow";
        static const char* kLabelTooltipDelayNormal = "label.tooltip_delay_normal";
        static const char* kLabelTooltipDelayFast   = "label.tooltip_delay_fast";
        static const char* kMenuTempo          = "menu.tempo";
        static const char* kMenuFormantMode    = "menu.formant_mode";
        static const char* kMenuFormantLegacy  = "menu.formant_legacy";
        static const char* kMenuFormantMulti   = "menu.formant_multi";
        static const char* kMenuSavePluginPresetAs = "menu.save_plugin_preset_as";
        static const char* kMenuDeletePluginPreset = "menu.delete_plugin_preset";
        static const char* kTooltipCurveOptions = "tooltip.curve_options";
        static const char* kTooltipPlay        = "tooltip.play";
        static const char* kTooltipStop        = "tooltip.stop";
        static const char* kTooltipRewind      = "tooltip.rewind";

        // Tab keys
        static const char* kTabLive            = "tab.live";
        static const char* kTabCurveEditor     = "tab.curve_editor";

        // Label keys
        static const char* kLabelSpeed         = "label.speed";
        static const char* kLabelAmount        = "label.amount";
        static const char* kLabelScale         = "label.scale";
        static const char* kLabelRoot          = "label.root";
        static const char* kLabelKeySource     = "label.key_source";
        static const char* kLabelCompanionGroup = "label.companion_group";
        static const char* kLabelKeyDetect      = "label.key_detect";
        static const char* kLabelVolume        = "label.volume";
        static const char* kLabelBlend         = "label.blend";
        static const char* kLabelFlex          = "label.flex";
        static const char* kLabelHumanize      = "label.humanize";
        static const char* kLabelVibrato       = "label.vibrato";
        static const char* kLabelAttackBtn      = "label.attack_btn";
        static const char* kLabelAttackRelease  = "label.attack_release";
        static const char* kLabelFormant       = "label.formant";
        static const char* kLabelReverb        = "label.reverb";
        static const char* kLabelMix           = "label.mix";
        static const char* kLabelHarmony       = "label.harmony";
        static const char* kLabelFormantMode   = "label.formant_mode";
        static const char* kLabelFormantLegacy  = "label.formant_legacy";
        static const char* kLabelFormantMulti   = "label.formant_multi";
        static const char* kLabelCorrectionMode = "label.correction_mode";
        static const char* kLabelModern         = "label.modern";
        static const char* kLabelTransparent    = "label.transparent";
        static const char* kLabelHardTune       = "label.hard_tune";
        static const char* kLabelBypass         = "label.bypass";
        static const char* kLabelMidiOut        = "label.midi_out";
        static const char* kLabelUseVoice       = "label.use_voice";
        static const char* kLabelSnap           = "label.snap";
        static const char* kLabelSnapGrid       = "label.snap_grid";
        static const char* kLabelStepMode       = "label.step_mode";
        static const char* kLabelClear          = "label.clear";
        static const char* kLabelPresets        = "label.presets";
        static const char* kLabelHelp           = "label.help";
        static const char* kLabelUpdates        = "label.updates";
        static const char* kUseVoice            = "label.use_voice";
        static const char* kLabelHarmonyBtn     = "label.harmony_btn";
        static const char* kLabelHarmonyFollow   = "label.harmony_follow";
        static const char* kLabelHarmonyGainMatch = "label.harmony_gain_match";
        static const char* kLabelFormantBtn     = "label.formant_btn";
        static const char* kLabelNoiseGate     = "label.noise_gate";
        static const char* kTooltipNoiseGate   = "tooltip.noise_gate";
        static const char* kLabelThreshold     = "label.threshold";
        static const char* kTooltipThreshold   = "tooltip.threshold";
        static const char* kLabelUpwardComp     = "label.upward_comp";
        static const char* kTooltipUpwardCompEn = "tooltip.upward_comp_enable";
        static const char* kTooltipEffectsMore = "tooltip.effects_more";
        // The Harmony fold: the chevron on the frame's right edge hides the four knobs.
        static const char* kTooltipHarmonyMore = "tooltip.harmony_more";

        // The Reverb frame chevron: the Harmony column and the Ducking amount fold away,
        // the Lead column stays.
        static const char* kTooltipReverbMore  = "tooltip.reverb_more";
        static const char* kTooltipUpwardCompAmount = "tooltip.upward_comp_amount";
        static const char* kLabelReverbBtn      = "label.reverb_btn";
        static const char* kLabelPadReverbBtn   = "label.pad_reverb_btn";
        // The two knobs inside a voice column are captioned by the ROOM they feed, not by
        // the voice: the switch above them already carries the voice name.
        static const char* kLabelRoom           = "label.room";
        static const char* kLabelHall           = "label.hall";

        // Frame names: each bottom-row frame carries a vertical spine on its left edge naming it.
        // The band width is fixed, so the translation pays in length along the spine, never in width.
        static const char* kFrameTitleCorrection   = "frame.title.correction";
        static const char* kFrameTitleKeyScale     = "frame.title.keyscale";
        static const char* kFrameTitleEffects      = "frame.title.effects";
        static const char* kFrameTitleReverb       = "frame.title.reverb";
        static const char* kFrameTitleHarmony      = "frame.title.harmony";
        static const char* kLabelDuckBtn        = "label.duck_depth";
        static const char* kLabelLimiterBtn     = "label.limiter_btn";
        static const char* kLabelDouble         = "label.double";
        static const char* kLabelDeesser        = "label.deesser";
        // Saturation: the master drive stage. Captions sit under a knob, so they stay short.
        static const char* kLabelSaturation       = "label.saturation";
        static const char* kLabelSaturationDrive  = "label.saturation_drive";
        static const char* kLabelSaturationWarmth = "label.saturation_warmth";
        // Delay: the tempo-synced ping-pong stage. Same caption family as saturation's — short
        // words under knobs; the division combo items are musical fractions, locale-independent,
        // so they never enter any dictionary.
        static const char* kLabelDelay           = "label.delay";
        static const char* kLabelDelayDivision   = "label.delay_division";
        static const char* kLabelDelayMix        = "label.delay_mix";
        static const char* kLabelDelayFeedback   = "label.delay_feedback";
        static const char* kLabelTone           = "label.tone";
        static const char* kLabelModernBtn      = "label.modern_btn";
        static const char* kLabelTransparentBtn = "label.transparent_btn";
        static const char* kLabelMidiTargetBtn  = "label.midi_target_btn";
        static const char* kLabelMidiFollowBadge = "label.midi_follow_badge";
        static const char* kLabelDebug          = "label.debug";
        static const char* kLabelAutoScroll     = "label.auto_scroll";
        static const char* kLabelMeasures       = "label.measures";
        static const char* kLabelMorph          = "label.morph";
        static const char* kLabelCpu            = "label.cpu";
        static const char* kLabelMeterGr        = "label.meter_gr";
        static const char* kLabelMeterTrim      = "label.meter_trim";

        // Scale keys
        static const char* kScaleChromatic      = "scale.chromatic";
        static const char* kScaleMajor          = "scale.major";
        static const char* kScaleMelodicMinor   = "scale.melodic_minor";
        static const char* kScaleHarmonicMinor  = "scale.harmonic_minor";
        static const char* kScaleNaturalMinor   = "scale.natural_minor";
        static const char* kScaleMajorPentatonic = "scale.major_pentatonic";
        static const char* kScaleMinorPentatonic = "scale.minor_pentatonic";
        static const char* kScaleBlues          = "scale.blues";
        static const char* kScaleDorian         = "scale.dorian";
        static const char* kScalePhrygian       = "scale.phrygian";
        static const char* kScaleLydian         = "scale.lydian";
        static const char* kScaleMixolydian     = "scale.mixolydian";
        static const char* kScaleLocrian        = "scale.locrian";
        static const char* kScaleCustom         = "scale.custom";

        // Harmony keys
        static const char* kHarmonyNone            = "harmony.none";
        static const char* kHarmony3rdBelow        = "harmony.3rd_below";
        static const char* kHarmony3rdAbove        = "harmony.3rd_above";
        static const char* kHarmony3rdBelowAbove   = "harmony.3rd_below_above";
        static const char* kHarmony4thBelow        = "harmony.4th_below";
        static const char* kHarmony4thAbove        = "harmony.4th_above";
        static const char* kHarmony4thBelowAbove   = "harmony.4th_below_above";
        static const char* kHarmony5thBelow        = "harmony.5th_below";
        static const char* kHarmony5thAbove        = "harmony.5th_above";
        static const char* kHarmony5thBelowAbove   = "harmony.5th_below_above";
        static const char* kHarmony3rdBelow5thAbove = "harmony.3rd_below_5th_above";
        static const char* kHarmony5thBelow3rdAbove = "harmony.5th_below_3rd_above";
        static const char* kHarmonyOctaveBelow     = "harmony.octave_below";
        static const char* kHarmonyOctaveAbove     = "harmony.octave_above";
        static const char* kHarmonyOctaveBelowAbove = "harmony.octave_below_above";
        static const char* kHarmonyVocalStack3     = "harmony.vocal_stack_3";
        static const char* kHarmonyVocalStack4     = "harmony.vocal_stack_4";
        static const char* kHarmonyPowerChord      = "harmony.power_chord";
        static const char* kHarmonyParallel3rd     = "harmony.parallel_3rd";
        static const char* kHarmonyDrone           = "harmony.drone";
        static const char* kHarmonyUnison2         = "harmony.unison2";
        static const char* kHarmonyUnisonOctaves4  = "harmony.unison_octaves4";

        // Voice Type keys (vocal register selector for the pitch detector)
        // The display label combines the voice type and the note range in Hz/MIDI.
        // Examples: "Bass (E2-E4)", "Tenor (C3-C5)".
        static const char* kVoiceTypeUniversal   = "voice_type.universal";
        static const char* kVoiceTypeBass        = "voice_type.bass";
        static const char* kVoiceTypeBaritone    = "voice_type.baritone";
        static const char* kVoiceTypeTenor       = "voice_type.tenor";
        static const char* kVoiceTypeAlto        = "voice_type.alto";
        static const char* kVoiceTypeSoprano     = "voice_type.soprano";
        // Sub-ranges for the formatted label "Type (min-max)"
        static const char* kVoiceTypeLabel       = "label.voice_type";
        static const char* kVoiceTypeRangeFormat = "voice_type.range_format"; // "Bass (%s-%s)"
        static const char* kTooltipVoiceType     = "tooltip.voice_type";

        // Voice Type Mode keys (who owns the register: manual choice, suggestion, automatic)
        static const char* kLabelVoiceTypeMode      = "label.voice_type_mode";
        static const char* kTooltipVoiceTypeMode    = "tooltip.voice_type_mode";
        static const char* kVoiceTypeModeOff        = "voice_type_mode.off";
        static const char* kVoiceTypeModeSuggest    = "voice_type_mode.suggest";
        static const char* kVoiceTypeModeAuto       = "voice_type_mode.auto";
        // Badge beside the Voice Type combo: "Detected: <register>". %s is a voice type label.
        static const char* kVoiceTypeDetectedFormat = "voice_type.detected_format";

        // Formant Strategy keys
        static const char* kLabelFormantStrategy   = "label.formant_strategy";
        static const char* kTooltipFormantStrategy  = "tooltip.formant_strategy";
        static const char* kFormantStrategySubtle   = "formant_strategy.subtle";
        static const char* kFormantStrategyBalanced = "formant_strategy.balanced";
        static const char* kFormantStrategyMarked   = "formant_strategy.marked";
        static const char* kFormantStrategyReactive = "formant_strategy.reactive";
        static const char* kFormantStrategyPrecise  = "formant_strategy.precise";

        // Tooltip keys
        static const char* kTooltipZoomIn      = "tooltip.zoom_in";
        static const char* kTooltipZoomOut     = "tooltip.zoom_out";
        static const char* kTooltipScrollUp    = "tooltip.scroll_up";
        static const char* kTooltipScrollDown  = "tooltip.scroll_down";
        static const char* kTooltipResetView   = "tooltip.reset_view";
        static const char* kTooltipSnapToScale = "tooltip.snap_to_scale";
        static const char* kTooltipSnapToGrid  = "tooltip.snap_to_grid";
        static const char* kTooltipStepMode    = "tooltip.step_mode";
        static const char* kTooltipClearAll    = "tooltip.clear_all";
        static const char* kTooltipPresets     = "tooltip.presets";
        static const char* kTooltipMidiOut     = "tooltip.midi_out";
        static const char* kTooltipCorrection  = "tooltip.correction";
        static const char* kTooltipHarmonyEn   = "tooltip.harmony_enable";
        static const char* kTooltipHarmonyFollow = "tooltip.harmony_follow";
        static const char* kTooltipHarmonyGainMatch = "tooltip.harmony_gain_match";
        static const char* kTooltipHarmonyAttack = "tooltip.harmony_attack";
        static const char* kTooltipHarmonyFormant = "tooltip.harmony_formant";
        static const char* kTooltipDoubleAmount = "tooltip.double_amount";
        static const char* kTooltipDoubleEn    = "tooltip.double_enable";
        static const char* kTooltipDeesserEnable       = "tooltip.deesser_enable";
        static const char* kTooltipDeesserAmount       = "tooltip.deesser_amount";
        // Saturation tooltips: the drive knob is a soft tanh clipper, warmth is the warm
        // low-pass that tames the harmonics it adds. Naming stays drive / warmth.
        static const char* kTooltipSaturationEnable    = "tooltip.saturation_enable";
        static const char* kTooltipSaturationDrive     = "tooltip.saturation_drive";
        static const char* kTooltipSaturationWarmth    = "tooltip.saturation_warmth";
        // Delay tooltips: the switch, the mix, the note value of the echo and the repeats.
        static const char* kTooltipDelayEn       = "tooltip.delay_enable";
        static const char* kTooltipDelayMix      = "tooltip.delay_mix";
        static const char* kTooltipDelayDivision = "tooltip.delay_division";
        static const char* kTooltipDelayFeedback = "tooltip.delay_feedback";
        // Reverb bus tooltips: one per switch and one per send, plus the ducker. Each names
        // the ROOM the amount feeds and what it does to the voice, because the missing word
        // "send" was exactly what made the old controls obscure.
        static const char* kTooltipLeadReverbEn    = "tooltip.lead_reverb_enable";
        static const char* kTooltipHarmonyReverbEn = "tooltip.harmony_reverb_enable";
        static const char* kTooltipLeadRoom        = "tooltip.lead_room_send";
        static const char* kTooltipLeadHall        = "tooltip.lead_hall_send";
        static const char* kTooltipHarmonyRoom     = "tooltip.harmony_room_send";
        static const char* kTooltipHarmonyHall     = "tooltip.harmony_hall_send";
        static const char* kTooltipReverbDucking   = "tooltip.reverb_duck_depth";
        static const char* kTooltipLimiterEn    = "tooltip.limiter_enable";
        static const char* kTooltipOutputTrim   = "tooltip.output_trim";
        static const char* kTooltipOutputMeter  = "tooltip.output_meter";
        static const char* kTooltipFormant     = "tooltip.formant_enable";
        static const char* kTooltipFlexTune    = "tooltip.flex_tune";
        static const char* kTooltipHumanize    = "tooltip.humanize";
        static const char* kTooltipVibrato     = "tooltip.vibrato";
        static const char* kTooltipAttack       = "tooltip.attack";
        static const char* kTooltipAttackRelease = "tooltip.attack_release";
        static const char* kTooltipKeySource    = "tooltip.key_source";
        static const char* kTooltipKeyDetect     = "tooltip.key_detect";
        static const char* kTooltipCompanionGroup = "tooltip.companion_group";
        static const char* kTooltipSpeed       = "tooltip.speed";
        static const char* kTooltipAmount      = "tooltip.amount";
        static const char* kTooltipAdvanced    = "tooltip.advanced";
        static const char* kTooltipVolume      = "tooltip.volume";
        static const char* kTooltipBlend       = "tooltip.blend";
        static const char* kTooltipToneColor   = "tooltip.tone_color";
        static const char* kTooltipAB          = "tooltip.ab_comparison";
        static const char* kTooltipReset       = "tooltip.reset_transport";
        static const char* kTooltipCheckUpdates      = "tooltip.check_updates";
        static const char* kTooltipMorphDrag         = "tooltip.morph_drag";
        static const char* kTooltipMorphLabel        = "tooltip.morph_label";
        static const char* kTooltipResetTransportDetail = "tooltip.reset_transport_detail";
        static const char* kTooltipBypassIcon   = "tooltip.bypass_icon";
        static const char* kTooltipMidiOutIcon    = "tooltip.midi_out_icon";
        static const char* kTooltipMidiTarget    = "tooltip.midi_target";
        static const char* kTooltipMidiTargetIcon = "tooltip.midi_target_icon";
        static const char* kTooltipPresetGallery  = "tooltip.preset_gallery";
        static const char* kTooltipMenuOptions       = "tooltip.menu_options";
        static const char* kTooltipDebugWindow       = "tooltip.debug_window";
        static const char* kTooltipUpdateAvailable   = "tooltip.update_available";
        static const char* kTooltipUpdateReleases    = "tooltip.update_releases";
        static const char* kTooltipAbSlotA           = "tooltip.ab_slot_a";
        static const char* kTooltipAbSlotB           = "tooltip.ab_slot_b";
        static const char* kTooltipAutoScroll        = "tooltip.auto_scroll";
        static const char* kTooltipUndo              = "tooltip.undo";
        static const char* kTooltipRedo              = "tooltip.redo";
        static const char* kLabelUndo                = "label.undo";
        static const char* kLabelRedo                = "label.redo";
        static const char* kTooltipPluginPreset      = "tooltip.plugin_preset";
        static const char* kTooltipPluginPresetPrev = "tooltip.plugin_preset_prev";
        static const char* kTooltipPluginPresetNext = "tooltip.plugin_preset_next";
        static const char* kTooltipPluginPresetSave = "tooltip.plugin_preset_save";
        static const char* kButtonPianoRoll          = "button.piano_roll";
        static const char* kTooltipPianoRoll         = "tooltip.piano_roll";

        // Legend keys
        static const char* kLegendInput        = "legend.input";
        static const char* kLegendOutput       = "legend.output";
        static const char* kLegendHarmony      = "legend.harmony";
        static const char* kLegendScrollHint   = "legend.scroll_hint";
        static const char* kLegendZoomHint     = "legend.zoom_hint";
        static const char* kLegendInTune       = "legend.in_tune";

        // Status keys
        static const char* kStatusChecking       = "status.checking";
        static const char* kStatusUpdateAvailable = "status.update_available";
        static const char* kStatusUpToDate       = "status.up_to_date";
        static const char* kStatusUpdateFailed   = "status.update_failed";
        static const char* kStatusUpdatePrefix   = "status.update_prefix";

        // Help overlay keys
        static const char* kHelpTitle        = "help.title";
        static const char* kHelpCloseHint    = "help.close_hint";
        static const char* kHelpMouseWheel   = "help.mouse_wheel";
        static const char* kHelpCtrlWheel    = "help.ctrl_wheel";
        static const char* kHelpClickDrag    = "help.click_drag";
        static const char* kHelpDoubleClick  = "help.double_click";
        static const char* kHelpRightClick   = "help.right_click";
        static const char* kHelpCopy         = "help.copy";
        static const char* kHelpPaste        = "help.paste";
        static const char* kHelpDelete       = "help.delete";
        static const char* kHelpUndo         = "help.undo";
        static const char* kHelpRedo         = "help.redo";
        static const char* kHelpToggleHelp   = "help.toggle_help";
        static const char* kHelpScope        = "help.scope";

        // Dialog/Alert keys
        static const char* kDlgExport          = "dlg.export";
        static const char* kDlgExportPng       = "dlg.export_png";
        static const char* kDlgExportNotFound  = "dlg.export_not_found";
        static const char* kDlgImageSaved      = "dlg.image_saved";
        static const char* kDlgImageFailed     = "dlg.image_failed";
        static const char* kDlgSavePreset      = "dlg.save_preset";
        static const char* kDlgSavePresetDesc  = "dlg.save_preset_desc";
        static const char* kDlgSavePluginPreset    = "dlg.save_plugin_preset";
        static const char* kDlgSavePluginPresetDesc = "dlg.save_plugin_preset_desc";
        static const char* kDlgSave            = "dlg.save";
        static const char* kDlgInvalidName     = "dlg.invalid_name";
        static const char* kDlgEmptyName       = "dlg.empty_name";
        static const char* kDlgOverwrite       = "dlg.overwrite";
        static const char* kDlgOverwriteDesc   = "dlg.overwrite_desc";
        static const char* kDlgOverwriteBtn    = "dlg.overwrite_btn";
        static const char* kDlgPresetSaved     = "dlg.preset_saved";
        static const char* kDlgPresetSavedDesc = "dlg.preset_saved_desc";
        static const char* kDlgSaveFailed      = "dlg.save_failed";
        static const char* kDlgSaveFailedDesc  = "dlg.save_failed_desc";
        static const char* kDlgDeletePreset    = "dlg.delete_preset";
        static const char* kDlgDeletePresetDesc = "dlg.delete_preset_desc";
        static const char* kDlgDelete          = "dlg.delete";
        static const char* kDlgDeleteFailed    = "dlg.delete_failed";
        static const char* kDlgDeleteFailedDesc = "dlg.delete_failed_desc";
        static const char* kDlgPresetDeleted    = "dlg.preset_deleted";
        static const char* kDlgPresetDeletedDesc = "dlg.preset_deleted_desc";
        static const char* kDlgMidiLearn       = "dlg.midi_learn";
        static const char* kDlgMidiLearnDesc   = "dlg.midi_learn_desc";
        static const char* kDlgOk              = "dlg.ok";
        static const char* kDlgDelete_         = "dlg.delete_";

        // MIDI Learn parameter name keys
        static const char* kMidiLearnSpeed         = "midi_learn.speed";
        static const char* kMidiLearnAmount        = "midi_learn.amount";
        static const char* kMidiLearnFormant       = "midi_learn.formant";
        static const char* kMidiLearnLeadRoom      = "midi_learn.lead_room_send";
        static const char* kMidiLearnLeadHall      = "midi_learn.lead_hall_send";
        static const char* kMidiLearnHarmonyRoom   = "midi_learn.harmony_room_send";
        static const char* kMidiLearnHarmonyHall   = "midi_learn.harmony_hall_send";
        static const char* kMidiLearnReverbDucking = "midi_learn.reverb_duck_depth";
        static const char* kMidiLearnOutputTrim    = "midi_learn.output_trim";
        static const char* kMidiLearnFlexTune      = "midi_learn.flex_tune";
        static const char* kMidiLearnHumanize      = "midi_learn.humanize";
        static const char* kMidiLearnVibrato       = "midi_learn.vibrato";
        static const char* kMidiLearnAttack         = "midi_learn.attack";
        static const char* kMidiLearnAttackRelease  = "midi_learn.attack_release";
        static const char* kMidiLearnHarmonyGain   = "midi_learn.harmony_gain";
        static const char* kMidiLearnHarmonyBlend  = "midi_learn.harmony_blend";
        static const char* kMidiLearnHarmonyTone   = "midi_learn.harmony_tone";
        static const char* kMidiLearnDelayMix      = "midi_learn.delay_mix";

        // PitchCurveEditor hint keys
        static const char* kHintScrollZoom  = "hint.scroll_zoom";
        static const char* kHintZoom        = "hint.zoom";
        static const char* kHintAddPoint    = "hint.add_point";
        static const char* kHintLiveMode    = "hint.live_mode";
    }

    /** Get the translation map for a given language. */
    inline const std::unordered_map<std::string, const char*>& getTranslations (Language lang)
    {
        using namespace Keys;

        static const std::unordered_map<std::string, const char*> english = {
            { kMenuTheme,          "Theme" },
            { kMenuDarkTheme,      "Dark Theme" },
            { kMenuLightTheme,     "Light Theme" },
            { kMenuLanguage,       "Language" },
            { kMenuLatency,        "Latency" },
            { kMenuMidiOut,        "MIDI Out" },
            { kMenuMidiTarget,     "Tuning follows MIDI IN" },
            { kMenuTuningType,     "Tuning Type" },
            { kMenuModern,         "Modern" },
            { kMenuTransparent,    "Transparent" },
            { kMenuPitchDetection, "Pitch Detection" },
            { kMenuCheckUpdates,   "Check for Updates" },
            { kMenuResetDefault,   "Reset to Default" },
            { kMenuBypass,         "Bypass" },
            { kMenuExportImage,    "Export as Image..." },
            { kMenuInterface,     "Interface" },
            { kMenuAdvanced,      "Advanced" },
            { kMenuAudioMidiSetup, "Audio/MIDI setup" },
            { kMenuLowLatency,     "Low Latency" },
            { kMenuQuality,        "Quality" },
            { kMenuSafe,           "Safe" },
            { kMenuDirectMonitoring, "Direct Monitoring" },
            { kMenuLatencyFast,    "Fast" },
            { kMenuLatencyStandard, "Standard" },
            { kMenuLatencyHigh,    "High quality" },
            { kMenuYinActive,      "YIN (active)" },
            { kMenuShowWaveform,   "Show Waveform" },
            { kMenuWaveformDisplay, "Waveform Display" },
            { kMenuWaveformLine,   "Line" },
            { kMenuWaveformMirror, "Mirror" },
            { kMenuWaveformSpectral, "Spectral" },
            { kMenuMidiLearn,      "MIDI Learn" },
            { kMenuChordDetection, "Chord Detection" },
            { kMenuKeyboardShortcuts, "Keyboard Shortcuts" },
            { kMenuConfirmReset,   "Confirm Reset" },
            { kMenuGuidedTour, "Guided tour" },
            { kTourBack, "Back" },
            { kTourNext, "Next" },
            { kTourFinish, "Finish" },
            { kTourSkip, "Skip tour" },
            { kTourStep1Title, "Live listening or curve editing" },
            { kTourStep1Body, "Use this switch to move between Live mode, where you sing and hear the correction, and the Curve Editor, where you draw the correction yourself." },
            { kTourStep2Title, "Key and scale" },
            { kTourStep2Body, "Pick the key and scale of your song here. With detection on, OpenVoxTuner finds them from your singing or from the sidechain." },
            { kTourStep3Title, "Speed and amount" },
            { kTourStep3Body, "These two knobs are the heart of the correction: Speed sets how fast the pitch is pulled to the scale, Amount sets how strongly. The switch next to them chooses the correction character." },
            { kTourStep4Title, "Harmonies" },
            { kTourStep4Body, "Turn harmonies on, then choose how the harmony voices follow your singing - from a single third to full chords with up to 22 voicings." },
            { kTourStep5Title, "Curve Editor and imports" },
            { kTourStep5Body, "Here you can draw the correction by hand and adjust the detected curve note by note. You can also drop a MIDI or audio file anywhere on the editor to turn its sung notes into a curve." },
            { kMenuCancel,         "Cancel" },
            { kMenuDebugWindow,    "Debug Window" },
            { kMenuMorphSetSource, "Set Source (Current)" },
            { kMenuMorphSetTargetA, "Set Target from A/B Slot A" },
            { kMenuMorphSetTargetB, "Set Target from A/B Slot B" },
            { kMenuMorphAtoB,      "Morph A -> B" },
            { kMenuMorphUndo,      "Undo Morph" },
            { kMenuMorphReset,     "Reset Morph" },
            { kMenuSavePresetAs,   "Save Preset As..." },
            { kMenuDeletePreset,   "Delete..." },
            { kMenuFactory,        "Factory" },
            { kMenuCustom,         "Custom" },
            { kMenuSavePluginPresetAs, "Save Plugin Preset As..." },
            { kMenuDeletePluginPreset, "Delete..." },
            { kMenuCleanCurves,    "Clean Curves" },
            { kMenuResetPlayhead,  "Reset Playhead" },
            { kMenuCurvePresets,   "Curve Presets" },
            { kMenuPresetGallery,  "Preset Gallery" },
            { kMenuAutoScroll,     "Auto-Scroll" },
            { kMenuShowInputTrace, "Show Input Trace" },
            { kMenuShowHarmoniesTrace, "Show Harmonies Trace" },
            { kMenuLoopPlayhead,   "Loop Playhead (Measures)" },
            { kMenuImportMidi,    "Import MIDI..." },
            { kMenuTooltipDelay,   "Tooltip Delay" },
            { kLabelTooltipDelaySlow,   "Slow" },
            { kLabelTooltipDelayNormal, "Normal" },
            { kLabelTooltipDelayFast,   "Fast" },
            { kMenuTempo,          "Tempo" },
            { kMidiDialogTitle,    "Import MIDI" },
            { kMidiErrorCannotOpen, "Cannot open the MIDI file." },
            { kMidiErrorInvalid,   "Invalid MIDI file format." },
            { kMidiErrorTooFew,    "The MIDI file contains fewer than 2 notes." },
            { kMidiErrorWrongTab,  "Please switch to the Curve Editor tab before importing MIDI files." },
            { kMidiStrategy,       "Strategy:" },
            { kMidiChannel,        "Channel:" },
            { kMidiStrategyHighest, "Highest note (lead melody)" },
            { kMidiStrategyLowest,  "Lowest note (bass line)" },
            { kMidiStrategyLoudest, "Loudest note (by velocity)" },
            { kMidiStrategyChannel, "Specific MIDI channel" },
            { kMidiBtnImport,      "Import" },
            { kMenuImportAudio,    "Import Audio..." },
            { kAudioDialogTitle,   "Import Audio" },
            { kAudioErrorWrongTab, "Please switch to the Curve Editor tab before importing audio files." },
            { kAudioErrorNoNotes,  "No sung pitch was detected in this audio file." },
            { kAudioErrorTooFew,   "The audio file contains fewer than 2 detected notes." },
            { kAudioDuration,      "Duration:" },
            { kAudioSampleRate,    "Sample rate:" },
            { kAudioChannels,      "Channels:" },
            { kAudioNotesDetected, "Detected notes:" },
            { kAudioSnapToScale,   "Snap to scale" },
            { kAudioFormatsHint,   "Supported formats: WAV, AIFF, FLAC, OGG (MP3 is not supported)." },
            { kAudioBtnImport,     "Import" },
            { kMenuFormantMode,    "Formant Mode" },
            { kMenuFormantLegacy,  "Legacy" },
            { kMenuFormantMulti,   "MultiFormant" },
            { kTooltipCurveOptions, "Curve editor options" },
            { kTooltipPlay,        "Play (start the standalone timeline)" },
            { kTooltipStop,        "Stop (freeze the standalone timeline for editing)" },
            { kTooltipRewind,      "Return to start (reset the playhead to the beginning)" },
            { kTabLive,            "Live" },
            { kTabCurveEditor,     "Curve Editor" },
            { kLabelSpeed,         "Speed (ms)" },
            { kLabelAmount,        "Amount" },
            { kLabelScale,         "Scale" },
            { kLabelRoot,          "Root" },
            { kLabelKeySource,     "Key Src" },
            { kLabelCompanionGroup, "Group" },
            { kLabelKeyDetect,      "Key/Scale Detection" },
            { kLabelVolume,        "Volume" },
            { kLabelBlend,         "Blend" },
            { kTooltipSpeed,        "Correction speed in milliseconds. Lower = faster pitch tracking." },
            { kTooltipAmount,       "Correction amount (0% = natural, 100% = fully corrected to target)." },
            { kTooltipAdvanced,      "Show / hide the advanced correction knobs (Humanize, Vibrato)." },
            { kTooltipVolume,       "Harmony voices output volume." },
            { kTooltipBlend,        "Balance between the lead vocal and the generated harmony voices." },
            { kLabelFlex,          "Flex" },
            { kLabelHumanize,      "Humanize" },
            { kLabelVibrato,       "Vibrato" },
            { kLabelAttackBtn,     "Attack" },
            { kLabelAttackRelease, "Rel" },
            {kLabelFormant,       "Formant" },
            { kLabelReverb,        "Reverb" },
            { kLabelMix,           "Mix" },
            { kLabelHarmony,       "Harmony" },
            { kLabelFormantMode,   "Formant Mode" },
            { kLabelFormantLegacy,  "Legacy" },
            { kLabelFormantMulti,   "MultiFormant" },
            { kLabelCorrectionMode, "Correction Mode" },
            { kLabelModern,         "Modern" },
            { kLabelTransparent,    "Transparent" },
            { kLabelBypass,         "Bypass" },
            { kLabelMidiOut,        "MIDI Out" },
            { kLabelUseVoice,       "Use Voice" },
            { kLabelSnap,           "Snap to Scale" },
            { kLabelSnapGrid,       "Snap to Grid" },
            { kLabelStepMode,       "Step Mode" },
            { kLabelClear,          "Clear" },
            { kLabelPresets,        "Presets" },
            { kLabelHelp,           "Help" },
            { kLabelUpdates,        "Updates" },
            { kUseVoice,            "Use Voice" },
            { kLabelHarmonyBtn,     "Harmony" },
            { kLabelHarmonyFollow,  "Follow Lead" },
            { kLabelHarmonyGainMatch, "Gain Match" },
            { kLabelFormantBtn,     "Formant" },
            { kLabelNoiseGate,   "Gate" },
            { kTooltipNoiseGate, "Enable/disable noise gate on input audio." },
            { kLabelUpwardComp,     "Compress" },
            { kTooltipUpwardCompEn,  "Enable/disable the upward compressor: it lifts the quiet parts of the voice so the correction stays even." },
            { kTooltipEffectsMore, "Show Formant and De-Esser" },
            { kTooltipHarmonyMore, "Show / hide the Harmony knobs (Volume, Blend, Formant, Attack)" },
            { kTooltipReverbMore, "Show / hide the Harmony column and the Ducking amount; the Lead column stays visible." },
            { kTooltipUpwardCompAmount, "Amount of upward compression applied to quiet passages." },
            { kLabelThreshold,   "Threshold" },
            { kTooltipThreshold, "Noise gate threshold in dB. Signals below this level are muted." },
            { kLabelReverbBtn,      "Lead" },          // the room is named for the voice it carries, not for the effect
            { kLabelPadReverbBtn,   "Harmony" },
            { kLabelRoom,           "Room" },
            { kLabelHall,           "Hall" },

            { kLabelDuckBtn,        "Ducking" },
            { kLabelLimiterBtn,     "Limit" },
            { kLabelDouble,         "Doubler" },
            { kLabelTone,           "Tone" },
            { kLabelModernBtn,      "Modern" },
            { kLabelTransparentBtn, "Transparent" },
            { kLabelHardTune,       "Hard" },
            { kLabelMidiTargetBtn,  "MIDI TGT" },
            { kLabelMidiFollowBadge, "FOLLOWS MIDI IN" },
            { kLabelDebug,          "Debug" },
            { kLabelAutoScroll,     "Auto-Scroll" },
            { kLabelMeasures,       "Measures" },
            { kLabelMorph,          "Morph" },
            { kLabelCpu,            "CPU " },
            { kLabelMeterGr,        "GR" },
            { kLabelMeterTrim,      "TRIM" },
            { kScaleChromatic,        "Chromatic" },
            { kScaleMajor,            "Major" },
            { kScaleMelodicMinor,     "Melodic Minor" },
            { kScaleHarmonicMinor,    "Harmonic Minor" },
            { kScaleNaturalMinor,     "Natural Minor" },
            { kScaleMajorPentatonic,  "Major Pentatonic" },
            { kScaleMinorPentatonic,  "Minor Pentatonic" },
            { kScaleBlues,            "Blues" },
            { kScaleDorian,           "Dorian" },
            { kScalePhrygian,         "Phrygian" },
            { kScaleLydian,           "Lydian" },
            { kScaleMixolydian,       "Mixolydian" },
            { kScaleLocrian,          "Locrian" },
            { kScaleCustom,           "Custom" },
            { kHarmonyNone,            "None" },
            { kHarmony3rdBelow,        "3rd Below" },
            { kHarmony3rdAbove,        "3rd Above" },
            { kHarmony3rdBelowAbove,   "3rd Below + Above" },
            { kHarmony4thBelow,        "4th Below" },
            { kHarmony4thAbove,        "4th Above" },
            { kHarmony4thBelowAbove,   "4th Below + Above" },
            { kHarmony5thBelow,        "5th Below" },
            { kHarmony5thAbove,        "5th Above" },
            { kHarmony5thBelowAbove,   "5th Below + Above" },
            { kHarmony3rdBelow5thAbove, "3rd Below + 5th Above" },
            { kHarmony5thBelow3rdAbove, "5th Below + 3rd Above" },
            { kHarmonyOctaveBelow,     "Octave Below" },
            { kHarmonyOctaveAbove,     "Octave Above" },
            { kHarmonyOctaveBelowAbove, "Octave Below + Above" },
            { kHarmonyVocalStack3,     "Vocal Stack (3 voices)" },
            { kHarmonyVocalStack4,     "Vocal Stack (4 voices)" },
            { kHarmonyPowerChord,      "Power Chord" },
            { kHarmonyParallel3rd,     "Parallel 3rd" },
            { kHarmonyDrone,           "Drone" },
            { kHarmonyUnison2,         "Unison (2 voices)" },
            { kHarmonyUnisonOctaves4,  "Unison + Octaves (4 voices)" },
            { kVoiceTypeUniversal,    "Universal" },
            { kVoiceTypeBass,         "Bass (E2-E4)" },
            { kVoiceTypeBaritone,     "Baritone (A2-A4)" },
            { kVoiceTypeTenor,        "Tenor (C3-C5)" },
            { kVoiceTypeAlto,         "Alto (F3-F5)" },
            { kVoiceTypeSoprano,      "Soprano (C4-C6)" },
            { kVoiceTypeLabel,        "Voice Type" },
            { kVoiceTypeRangeFormat,  "%s (%s-%s)" },
            { kTooltipVoiceType,       "Narrows the pitch detection to one voice type. Universal (default) suits every voice. Bass / Baritone / Tenor / Alto / Soprano make the detection more accurate on that register. The De-Esser also works higher or lower to match the voice." },
            { kLabelVoiceTypeMode,      "Voice Type Mode" },
            { kTooltipVoiceTypeMode,    "Who owns the Voice Type register.\n  Off      - You set it by hand, nothing is measured.\n  Suggest  - The sung range is measured and the register that fits is shown; you accept it by hand.\n  Auto     - The measured register is applied once it stays stable, and widens back when the voice leaves its range. While Auto is on, the measurement decides." },
            { kVoiceTypeModeOff,        "Off" },
            { kVoiceTypeModeSuggest,    "Suggest" },
            { kVoiceTypeModeAuto,       "Auto" },
            { kVoiceTypeDetectedFormat, "Detected: %s" },
            { kLabelFormantStrategy,  "Formant Strategy" },
            { kTooltipFormantStrategy,  "How much the correction reshapes the voice's tone.\n  Subtle   - Barely touches the tone, the most natural.\n  Balanced - Keeps the tone clear and natural.\n  Marked   - Shapes the tone more, the correction is more audible.\n  Reactive - Follows vibrato and small pitch movements faster.\n  Precise  - Only shifts the tone, without colouring it." },
            { kFormantStrategySubtle,   "Subtle" },
            { kFormantStrategyBalanced, "Balanced" },
            { kFormantStrategyMarked,   "Marked" },
            { kFormantStrategyReactive, "Reactive" },
            { kFormantStrategyPrecise,  "Precise" },
            { kTooltipZoomIn,      "Zoom In (narrower range)" },
            { kTooltipZoomOut,     "Zoom Out (wider range)" },
            { kTooltipScrollUp,    "Scroll Up (higher pitches)" },
            { kTooltipScrollDown,  "Scroll Down (lower pitches)" },
            { kTooltipResetView,   "Reset Zoom and Scroll" },
            { kTooltipSnapToScale,    "Snap curve points to scale notes" },
            { kTooltipSnapToGrid,     "Snap curve points to beat grid" },
            { kTooltipStepMode,       "Staircase interpolation between notes" },
            { kTooltipClearAll,       "Clear all curve points" },
            { kTooltipPresets,        "Manage curve presets" },
            { kTooltipMidiOut,        "Enable MIDI Out" },
            { kTooltipCorrection,     "Modern = aggressive correction. Transparent = gentler, preserves transitions. Hard = the rawest snap (no smoothing, no formant preservation), for the hard-tune effect." },
            { kTooltipHarmonyEn,      "Enable/disable harmony generation." },
            { kTooltipHarmonyFollow,   "When on (default), the harmony voices follow the lead voice: they keep its vibrato and its timing and move with it, instead of staying locked to the scale. When off, every harmony note stays on the scale." },
            { kTooltipHarmonyGainMatch,  "When on (default), the harmony voices are lowered so the total volume stays at the level of the voice alone, whatever the number of harmony voices. The voice itself is untouched." },
            { kTooltipHarmonyAttack,  "Harmony Attack: per-voice fade-in duration. Smoother, more progressive harmony onsets. When the Noise Gate is on, the attack follows the gate." },
            { kTooltipHarmonyFormant, "Formant shift for harmony voices (semitones)" },
            { kTooltipDoubleAmount,  "Stereo doubler of the lead voice: a second copy, slightly out of tune and slightly delayed, spread to the other side. Works even when Harmony is off." },
            { kTooltipDoubleEn,       "Enable/disable the stereo doubler. The amount is kept when switched off." },
            { kLabelDeesser,          "De-Esser" },
            { kTooltipDeesserEnable,  "Tames the sibilants (s, sh, t) of the corrected lead voice. Switching off leaves the voice untouched." },
            { kTooltipDeesserAmount,  "How hard the de-esser works: one move sets the trigger level and the depth together. 0% does nothing, 100% is the deepest." },
            // Saturation: soft drive on the master output. Naming stays drive / warmth, never "tape".
            { kLabelSaturation,          "Saturation" },
            { kTooltipSaturationEnable,   "Adds a soft drive to the voice: more bite and presence. Switching off leaves the signal untouched." },
            { kTooltipSaturationDrive,   "How hard the soft clipper works: 0% is transparent, 100% is the hardest. The level is held automatically as you raise it." },
            { kTooltipSaturationWarmth,  "Warmth of the harmonics the drive creates: 0% keeps them bright, 100% rounds them off." },
            { kTooltipDelayFeedback,     "How much of each echo is sent back into the delay: 0 % gives one repeat, 100 % lets the echoes pile up." },
            { kTooltipDelayDivision,     "Length of the echo, as a note value synced to the host tempo, shortest first: 1/8T, 1/8, 1/4T, 1/8D, 1/4, 1/2T, 1/4D, 1/2 and 1/2D of a beat (D = dotted, T = triplet). The shorter the value, the closer the repeats." },
            { kTooltipDelayMix,          "How much of the echo is mixed in: 0 % leaves the voice dry, 100 % is the echo alone." },
            { kTooltipDelayEn,           "Enable/disable the delay: a tempo-synced echo on the voice, with the repeats spreading to the left and right." },
            { kLabelSaturationDrive,     "Drive" },
            { kLabelSaturationWarmth,    "Warmth" },
            // Delay captions. The division knob's note values (1/8D, 1/4T, ...) are musical
            // fractions and stay untranslated; D = dotted, T = triplet, as in every DAW.
            { kLabelDelay,              "Delay" },
            { kLabelDelayDivision,      "Division" },
            { kLabelDelayMix,           "Mix" },
            { kLabelDelayFeedback,      "Feedback" },
            { kTooltipLeadReverbEn,    "Lead reverb on/off. On applies the Room and Hall amounts already set on the two knobs below - they start on a balanced setting, so you can sing straight away. Off sends nothing: the voice stays completely dry." },
            { kTooltipHarmonyReverbEn, "Harmony reverb on/off. The harmony voices have their own Room and Hall amounts, separate from the lead, so the stack can sit in a wider space than the lead voice." },
            { kTooltipLeadRoom,        "How much of the lead goes into the short room (about 1.2 s of tail). It adds a close, natural space; the dry voice stays at full level, so turning it up never makes the voice quieter." },
            { kTooltipLeadHall,         "How much of the lead goes into the long hall (about 2.4 s). The voice keeps its own level and the hall only adds a tail behind it." },
            { kTooltipHarmonyRoom,     "How much of the harmony voices goes into the short room. A little here keeps the stack in the same close space as the lead." },
            { kTooltipHarmonyHall,     "How much of the harmony voices goes into the long hall. The stack takes it well: it gains size under the lead instead of fighting it." },
            { kTooltipReverbDucking,   "How far the room steps back while you sing: at 0 it never moves, at 100 % it drops by up to 12 dB when the voice is loud. The words stay clear without a gate cutting the tail. It follows the corrected lead, not the noise gate." },
            { kTooltipLimiterEn,       "Peak limiter on the output: it holds the peaks back instead of letting them clip. It adds no delay to the signal." },
            { kTooltipOutputTrim,     "Output trim in dB: the gain applied before the limiter. Use it to fit the plugin into a mix without touching the harmony balance." },
            { kTooltipOutputMeter,    "Bar: the level that leaves the plugin. Red: how much the limiter is pulling it down. Trim: your output trim." },
            { kTooltipFormant,        "Enable/disable formant shifting." },
            { kTooltipFlexTune,       "Deadband in cents: input pitch within this range is left uncorrected." },
            { kTooltipHumanize,       "Random pitch fluctuations in cents, added when correction is applied." },
            { kTooltipVibrato,        "Vibrato preservation (0-100%): correct against the smoothed center pitch so the vibrato modulation survives while the note still snaps to the scale." },
            { kTooltipAttack,           "Eases the correction off on note onsets, so the natural attack of each note is kept." },
            { kTooltipAttackRelease,   "Attack release (ms): how long the correction takes to ramp back to full after an onset." },
            { kTooltipKeySource,         "Where the key comes from when detection is on: Auto (the input is analysed), OpenVoxKey (the key sent by the OpenVoxKey companion app), or Sidechain (the sidechain input is analysed)." },
            { kTooltipKeyDetect,          "Key/Scale detection: when on, the key and the scale are detected automatically. Source: Auto (the input is analysed), OpenVoxKey (the key sent by the OpenVoxKey companion app), or Sidechain (the sidechain input is analysed). When off, you choose the key and the scale yourself." },
            { kTooltipCompanionGroup,   "Companion group letter. Must match the OpenVoxKey instance you want to receive the key from (A-D)." },
            { kTooltipToneColor,      "Tone color for synth harmonies." },
            { kTooltipAB,             "A/B: Click to toggle between slot A and B. Right-click to save current state." },
            { kTooltipReset,          "Reset playhead." },
            { kTooltipCheckUpdates,   "Check the latest OpenVoxTuner release on GitHub." },
            { kTooltipMorphDrag,      "Drag to morph between slot A (left) and slot B (right).\nDouble-click to snap to 50%.\nRight-click for options." },
            { kTooltipMorphLabel,     "Morph between two plugin states. Click A or B to set slots, then drag the slider." },
            { kTooltipResetTransportDetail, "Reset playhead.\nResets the internal timeline offset (useful in Standalone / classic VST3)." },
            { kTooltipBypassIcon,     "Bypass audio processing.\nWhen enabled, audio passes through without correction." },
            { kTooltipMidiOutIcon,    "Enable MIDI Out" },
            { kTooltipMidiTarget,    "Enable MIDI Target (follow): an incoming held MIDI note drives the correction target (the voice is tuned to the note)." },
            { kTooltipMidiTargetIcon, "Enable MIDI Target (follow)" },
            { kTooltipPresetGallery,  "Open the preset gallery" },
            { kTooltipMenuOptions,    "OpenVoxTuner options" },
            { kTooltipDebugWindow,    "Open debug window: MIDI log, attack/release testing" },
            { kTooltipUpdateAvailable, "Open the latest OpenVoxTuner release." },
            { kTooltipUpdateReleases, "Open the OpenVoxTuner releases page." },
            { kTooltipAbSlotA,        "Click: load slot A. Right-click: save current state." },
            { kTooltipAbSlotB,        "Click: load slot B. Right-click: save current state." },
            { kTooltipAutoScroll,     "Automatically scroll the editor view during playback" },
            { kTooltipUndo,           "Undo (Ctrl+Z)" },
            { kTooltipRedo,           "Redo (Ctrl+Y)" },
            { kLabelUndo,             "Undo" },
            { kLabelRedo,             "Redo" },
            { kTooltipPluginPreset,      "Plugin preset" },
            { kTooltipPluginPresetPrev,  "Previous preset" },
            { kTooltipPluginPresetNext,  "Next preset" },
            { kTooltipPluginPresetSave,  "Save plugin preset" },
            { kButtonPianoRoll,       "Piano Roll" },
            { kTooltipPianoRoll,      "Toggle the piano-roll editing metaphor (notes snapped to the keyboard rows)" },
            { kLegendInput,           "Input" },
            { kLegendOutput,          "Output" },
            { kLegendHarmony,         "Harm." },
            { kLegendScrollHint,      "Wheel: Scroll" },
            { kLegendZoomHint,        "Ctrl+Whl: Zoom" },
            { kLegendInTune,          "in tune" },
            { kStatusChecking,        "Checking..." },
            { kStatusUpdateAvailable, "Update available" },
            { kStatusUpToDate,        "Up to date" },
            { kStatusUpdateFailed,    "Update check failed" },
            { kStatusUpdatePrefix,    "Update " },
            { kHelpTitle,             "Keyboard Shortcuts & Mouse Controls" },
            { kHelpCloseHint,         "Click anywhere to close" },
            { kHelpMouseWheel,        "Scroll vertically (pitch)" },
            { kHelpCtrlWheel,         "Zoom in/out" },
            { kHelpClickDrag,         "Move curve points" },
            { kHelpDoubleClick,       "Add new curve point" },
            { kHelpRightClick,        "Delete curve point" },
            { kHelpCopy,              "Copy selected points" },
            { kHelpPaste,             "Paste copied points" },
            { kHelpDelete,            "Delete selected points" },
            { kHelpUndo,              "Undo" },
            { kHelpRedo,              "Redo" },
            { kHelpToggleHelp,        "Toggle this help overlay" },
            { kHelpScope,             "Shortcuts apply in the Curve Editor when it has focus" },
            { kDlgExport,             "Export" },
            { kDlgExportPng,          "Export current view as PNG" },
            { kDlgExportNotFound,     "Could not find the component to export." },
            { kDlgImageSaved,         "Image saved to:\n" },
            { kDlgImageFailed,        "Failed to save image." },
            { kDlgSavePreset,         "Save Preset" },
            { kDlgSavePresetDesc,     "Save the current Curve Editor configuration as a custom preset." },
            { kDlgSavePluginPreset,    "Save Plugin Preset" },
            { kDlgSavePluginPresetDesc, "Save the current plugin configuration as a custom preset." },
            { kDlgSave,               "Save" },
            { kDlgInvalidName,        "Invalid name" },
            { kDlgEmptyName,          "Preset name can't be empty." },
            { kDlgOverwrite,          "Overwrite preset?" },
            { kDlgOverwriteDesc,      "A preset with this name already exists.\nOverwrite it?" },
            { kDlgOverwriteBtn,       "Overwrite" },
            { kDlgPresetSaved,        "Preset saved" },
            { kDlgPresetSavedDesc,    "Saved custom preset:\n" },
            { kDlgSaveFailed,         "Save failed" },
            { kDlgSaveFailedDesc,     "Couldn't write the preset file." },
            { kDlgDeletePreset,       "Delete preset?" },
            { kDlgDeletePresetDesc,   "Delete this custom preset permanently?\n" },
            { kDlgDelete,             "Delete" },
            { kDlgDeleteFailed,       "Delete failed" },
            { kDlgDeleteFailedDesc,   "Couldn't delete the preset file. Check permissions." },
            { kDlgPresetDeleted,      "Preset deleted" },
            { kDlgPresetDeletedDesc,  "Deleted custom preset:\n" },
            { kDlgMidiLearn,          "MIDI Learn" },
            { kDlgMidiLearnDesc,      "Move a MIDI controller to assign it to this parameter.\nPress Escape to cancel." },
            { kDlgOk,                 "OK" },
            { kDlgDelete_,            "Delete" },
            { kMidiLearnSpeed,        "Speed" },
            { kMidiLearnAmount,       "Amount" },
            { kMidiLearnFormant,      "Formant" },
            { kMidiLearnLeadRoom,      "Lead Room" },
            { kMidiLearnLeadHall,      "Lead Hall" },
            { kMidiLearnHarmonyRoom,   "Harmony Room" },
            { kMidiLearnHarmonyHall,   "Harmony Hall" },
            { kMidiLearnReverbDucking, "Reverb Ducking" },
            { kMidiLearnOutputTrim,   "Output Trim" },
            { kMidiLearnFlexTune,     "FlexTune" },
            { kMidiLearnHumanize,     "Humanize" },
            { kMidiLearnVibrato,       "Vibrato" },
            { kMidiLearnAttack,         "Attack" },
            { kMidiLearnAttackRelease,  "Attack Rel" },
            { kMidiLearnHarmonyGain,  "Harmony Gain" },
            { kMidiLearnHarmonyBlend, "Harmony Blend" },
            { kMidiLearnHarmonyTone,  "Harmony Tone" },
            { kMidiLearnDelayMix,     "Delay Mix" },
            { kFrameTitleCorrection,   "Correction" },
            { kFrameTitleKeyScale,     "Key & Scale" },
            { kFrameTitleEffects,      "Effects" },
            { kFrameTitleReverb,       "Reverb" },
            { kFrameTitleHarmony,      "Harmony" },
            { kHintScrollZoom,        "MouseWheel: Scroll | " },
            { kHintZoom,              "+MouseWheel: Zoom" },
            { kHintAddPoint,          "Double-click: Add point | Right-click: Curve presets" },
            { kHintLiveMode,          "Live Mode : switch to Curve Editor to edit" },
        };

        static const std::unordered_map<std::string, const char*> french = {
            { kMenuTheme,          "Theme" },
            { kMenuDarkTheme,      "Theme sombre" },
            { kMenuLightTheme,     "Theme clair" },
            { kMenuCleanCurves,    "Nettoyer les courbes" },
            { kMenuResetPlayhead,  "Reinitialiser le curseur" },
            { kMenuLanguage,       "Langue" },
            { kMenuLatency,        "Latence" },
            { kMenuMidiOut,        "Sortie MIDI" },
            { kMenuMidiTarget,     "Tuning suit entr\u00e9e MIDI" },
            { kMenuTuningType,     "Type d'accordage" },
            { kMenuModern,         "Moderne" },
            { kMenuTransparent,    "Transparent" },
            { kMenuPitchDetection, "Detection de hauteur" },
            { kMenuFormantMode,    "Mode Formant" },
            { kMenuFormantLegacy,  "Legacy" },
            { kMenuFormantMulti,   "MultiFormant" },
            { kMenuCheckUpdates,   "Verifier les mises a jour" },
            { kMenuResetDefault,   "Reinitialiser par defaut" },
            { kMenuBypass,         "Bypass" },
            { kMenuExportImage,    "Exporter en image..." },
            { kMenuInterface,     "Interface" },
            { kMenuAdvanced,      "Avanc\u00e9" },
            { kMenuAudioMidiSetup, "R\u00e9glages Audio/MIDI" },
            { kMenuLowLatency,     "Basse latence" },
            { kMenuQuality,        "Qualite" },
            { kMenuSafe,           "Securise" },
            { kMenuDirectMonitoring, "Surveillance directe" },
            { kMenuLatencyFast,    "Rapide" },
            { kMenuLatencyStandard, "Standard" },
            { kMenuLatencyHigh,    "Haute qualite" },
            { kMenuYinActive,      "YIN (actif)" },
            { kMenuShowWaveform,   "Afficher la forme d'onde" },
            { kMenuWaveformDisplay, "Affichage de la forme d'onde" },
            { kMenuWaveformLine,   "Ligne" },
            { kMenuWaveformMirror, "Miroir" },
            { kMenuWaveformSpectral, "Spectral" },
            { kMenuMidiLearn,      "Apprentissage MIDI" },
            { kMenuChordDetection, "D\u00e9tection d'accord" },
            { kMenuKeyboardShortcuts, "Keyboard Shortcuts" },
            { kMenuConfirmReset,   "Confirmer la reinitialisation" },
            { kMenuGuidedTour, "Visite guidée" },
            { kTourBack, "Retour" },
            { kTourNext, "Suivant" },
            { kTourFinish, "Terminer" },
            { kTourSkip, "Passer" },
            { kTourStep1Title, "Écoute en direct ou édition de courbe" },
            { kTourStep1Body, "Utilisez ce commutateur pour passer du mode Live, où vous chantez et entendez la correction, au Curve Editor, où vous dessinez la correction vous-même." },
            { kTourStep2Title, "Tonalité et gamme" },
            { kTourStep2Body, "Choisissez ici la tonalité et la gamme de votre morceau. Avec la détection activée, OpenVoxTuner les trouve à partir de votre chant ou du sidechain." },
            { kTourStep3Title, "Vitesse et quantité" },
            { kTourStep3Body, "Ces deux boutons sont au cœur de la correction : Speed règle la rapidité avec laquelle la hauteur est ramenée à la gamme, Amount son intensité. Le commutateur à côté choisit le caractère de la correction." },
            { kTourStep4Title, "Harmonies" },
            { kTourStep4Body, "Activez les harmonies, puis choisissez comment les voix d'harmonie suivent votre chant — d'une tierce simple aux accords complets, jusqu'à 22 combinaisons." },
            { kTourStep5Title, "Curve Editor et imports" },
            { kTourStep5Body, "Ici, vous pouvez dessiner la correction à la main et ajuster la courbe détectée note par note. Vous pouvez aussi déposer un fichier MIDI ou audio n'importe où sur l'éditeur pour transformer ses notes chantées en courbe." },
            { kMenuCancel,         "Annuler" },
            { kMenuDebugWindow,    "Fenetre de debug" },
            { kMenuMorphSetSource, "Definir la source (actuel)" },
            { kMenuMorphSetTargetA, "Definir la cible depuis le slot A" },
            { kMenuMorphSetTargetB, "Definir la cible depuis le slot B" },
            { kMenuMorphAtoB,      "Morpher A -> B" },
            { kMenuMorphUndo,      "Annuler le morph" },
            { kMenuMorphReset,     "Reinitialiser le morph" },
            { kMenuSavePresetAs,   "Sauvegarder le preset sous..." },
            { kMenuDeletePreset,   "Supprimer..." },
            { kMenuFactory,        "Usine" },
            { kMenuCustom,         "Personnalise" },
            { kMenuSavePluginPresetAs, "Sauvegarder le preset plugin sous..." },
            { kMenuDeletePluginPreset, "Supprimer..." },
            { kMenuCurvePresets,   "Presets de courbe" },
            { kMenuPresetGallery,  "Galerie de presets" },
            { kMenuAutoScroll,     "Auto-Scroll" },
            { kMenuShowInputTrace, "Afficher la trace d'entree" },
            { kMenuShowHarmoniesTrace, "Afficher la trace des harmonies" },
            { kMenuLoopPlayhead,   "Boucle playhead (Mesures)" },
            { kMenuImportMidi,    "Importer MIDI..." },
            { kMenuTooltipDelay,   "Delai d'infobulle" },
            { kLabelTooltipDelaySlow,   "Lent" },
            { kLabelTooltipDelayNormal, "Normal" },
            { kLabelTooltipDelayFast,   "Rapide" },
            { kMenuTempo,          "Tempo" },
            { kMidiDialogTitle,    "Importer MIDI" },
            { kMidiErrorCannotOpen, "Impossible d'ouvrir le fichier MIDI." },
            { kMidiErrorInvalid,   "Format de fichier MIDI invalide." },
            { kMidiErrorTooFew,    "Le fichier MIDI contient moins de 2 notes." },
            { kMidiErrorWrongTab,  "Veuillez basculer sur l'onglet Editeur de courbe avant d'importer des fichiers MIDI." },
            { kMidiStrategy,       "Strategie :" },
            { kMidiChannel,        "Canal :" },
            { kMidiStrategyHighest, "Note la plus aigue (melodie principale)" },
            { kMidiStrategyLowest,  "Note la plus basse (ligne de basse)" },
            { kMidiStrategyLoudest, "Note la plus forte (par velocite)" },
            { kMidiStrategyChannel, "Canal MIDI specifique" },
            { kMidiBtnImport,      "Importer" },
            { kMenuImportAudio,    "Importer un fichier audio..." },
            { kAudioDialogTitle,   "Importer un fichier audio" },
            { kAudioErrorWrongTab, "Veuillez basculer sur l'onglet Editeur de courbe avant d'importer des fichiers audio." },
            { kAudioErrorNoNotes,  "Aucune note chantee n'a ete detectee dans ce fichier audio." },
            { kAudioErrorTooFew,   "Le fichier audio contient moins de 2 notes detectees." },
            { kAudioDuration,      "Duree :" },
            { kAudioSampleRate,    "Frequence d'echantillonnage :" },
            { kAudioChannels,      "Canaux :" },
            { kAudioNotesDetected, "Notes detectees :" },
            { kAudioSnapToScale,   "Aligner sur la gamme" },
            { kAudioFormatsHint,   "Formats pris en charge : WAV, AIFF, FLAC, OGG (MP3 non pris en charge)." },
            { kAudioBtnImport,     "Importer" },
            { kTooltipCurveOptions,  "Options de l'editeur de courbe" },
            { kTooltipPlay,         "Lecture (demarrer la ligne temporelle standalone)" },
            { kTooltipStop,         "Stop (figer la ligne temporelle standalone pour l'edition)" },
            { kTooltipRewind,       "Retour au debut (reinitialiser le playhead)" },
            { kTabLive,            "Live" },
            { kTabCurveEditor,     "Editeur de courbe" },
            { kLabelSpeed,         "Vitesse (ms)" },
            { kLabelAmount,        "Intensite" },
            { kLabelScale,         "Gamme" },
            { kLabelRoot,          "Tonalite" },
            { kLabelKeySource,     "Source" },
            { kLabelCompanionGroup, "Groupe" },
            { kLabelKeyDetect,      "Detection tonalite/gamme" },
            { kLabelVolume,        "Volume" },
            { kLabelBlend,         "Mixage" },
            { kTooltipSpeed,        "Vitesse de correction en millisecondes. Plus bas = suivi de hauteur plus rapide." },
            { kTooltipAmount,       "Intensite de correction (0 % = naturel, 100 % = entierement corrige vers la cible)." },
            { kTooltipAdvanced,      "Afficher / masquer les réglages avancés de correction (Humanize, Vibrato)." },
            { kTooltipVolume,       "Volume de sortie des voix d'harmonie." },
            { kTooltipBlend,        "Equilibre entre la voix principale et les voix d'harmonie generees." },
            { kLabelFlex,          "Flex" },
            { kLabelHumanize,      "Humaniser" },
            { kLabelVibrato,       "Vibrato" },
            { kLabelAttackBtn,     "Attaque" },
            { kLabelAttackRelease, "Rel" },
            { kLabelFormant,       "Formant" },
            { kLabelReverb,        "Reverb" },
            { kLabelMix,           "Mix" },
            { kLabelHarmony,       "Harmonie" },
            { kLabelFormantMode,   "Mode Formant" },
            { kLabelFormantLegacy,  "Classique" },
            { kLabelFormantMulti,   "Multi-Formant" },
            { kLabelCorrectionMode, "Mode correction" },
            { kLabelModern,         "Moderne" },
            { kLabelTransparent,    "Transparent" },
            { kLabelBypass,         "Bypass" },
            { kLabelMidiOut,        "Sortie MIDI" },
            { kLabelUseVoice,       "Utiliser voix" },
            { kLabelSnap,           "Aligner a la gamme" },
            { kLabelSnapGrid,       "Aligner a la grille" },
            { kLabelStepMode,       "Mode marche" },
            { kLabelClear,          "Effacer" },
            { kLabelPresets,        "Presets" },
            { kLabelHelp,           "Aide" },
            { kLabelUpdates,        "Mises a jour" },
            { kUseVoice,            "Utiliser voix" },
            { kLabelHarmonyBtn,     "Harmonie" },
            { kLabelHarmonyFollow,  "Suivre lead" },
            { kLabelHarmonyGainMatch, "Gain Match" },
            { kLabelFormantBtn,     "Formant" },
            { kLabelNoiseGate,   "Gate" },
            { kTooltipNoiseGate, "Active/desactive le noise gate sur l'entree audio." },
            { kLabelUpwardComp,     "Compress" },
            { kTooltipUpwardCompEn,  "Active/désactive le compresseur vers le haut : il remonte les passages faibles de la voix pour que la correction reste régulière." },
            { kTooltipEffectsMore, "Afficher Formant et De-Esser" },
            { kTooltipHarmonyMore, "Afficher / masquer les boutons Harmony (Volume, Blend, Formant, Attack)" },
            { kTooltipReverbMore, "Afficher / masquer la colonne Harmonie et le réglage Ducking ; la colonne Lead reste visible." },
            { kTooltipUpwardCompAmount, "Intensite de la compression vers le haut sur les passages faibles." },
            { kLabelThreshold,   "Seuil" },
            { kTooltipThreshold, "Seuil du noise gate en dB. Les signaux en dessous sont coupes." },
            { kLabelReverbBtn,      "Lead" },          // jargon kept in French: the room carries the lead voice
            { kLabelPadReverbBtn,   "Harmonie" },
            { kLabelRoom,           "Salle" },
            { kLabelHall,           "Hall" },

            { kLabelDuckBtn,        "Ducking" },
            { kLabelLimiterBtn,     "Limiteur" },
            { kLabelDouble,         "Doubler" },
            { kLabelTone,           "Timbre" },
            { kLabelModernBtn,      "Moderne" },
            { kLabelTransparentBtn, "Transparent" },
            { kLabelHardTune,       "Hard" },
            { kLabelMidiTargetBtn,  "CIB. MIDI" },
            { kLabelMidiFollowBadge, "SUIT ENTREE MIDI" },
            { kLabelDebug,          "Debug" },
            { kLabelAutoScroll,     "Auto-Scroll" },
            { kLabelMeasures,       "Mesures" },
            { kLabelMorph,          "Morph" },
            { kLabelCpu,            "CPU " },
            { kLabelMeterGr,        "GR" },
            { kLabelMeterTrim,      "TRIM" },
            { kScaleChromatic,        "Chromatique" },
            { kScaleMajor,            "Majeur" },
            { kScaleMelodicMinor,     "Mineur melodique" },
            { kScaleHarmonicMinor,    "Mineur harmonique" },
            { kScaleNaturalMinor,     "Mineur naturel" },
            { kScaleMajorPentatonic,  "Pentatonique majeure" },
            { kScaleMinorPentatonic,  "Pentatonique mineure" },
            { kScaleBlues,            "Blues" },
            { kScaleDorian,           "Dorien" },
            { kScalePhrygian,         "Phrygien" },
            { kScaleLydian,           "Lydien" },
            { kScaleMixolydian,       "Mixolydien" },
            { kScaleLocrian,          "Locrien" },
            { kScaleCustom,           "Personnalise" },
            { kHarmonyNone,            "Aucun" },
            { kHarmony3rdBelow,        "3e dessous" },
            { kHarmony3rdAbove,        "3e dessus" },
            { kHarmony3rdBelowAbove,   "3e dessous + dessus" },
            { kHarmony4thBelow,        "4e dessous" },
            { kHarmony4thAbove,        "4e dessus" },
            { kHarmony4thBelowAbove,   "4e dessous + dessus" },
            { kHarmony5thBelow,        "5e dessous" },
            { kHarmony5thAbove,        "5e dessus" },
            { kHarmony5thBelowAbove,   "5e dessous + dessus" },
            { kHarmony3rdBelow5thAbove, "3e dessous + 5e dessus" },
            { kHarmony5thBelow3rdAbove, "5e dessous + 3e dessus" },
            { kHarmonyOctaveBelow,     "Octave dessous" },
            { kHarmonyOctaveAbove,     "Octave dessus" },
            { kHarmonyOctaveBelowAbove, "Octave dessous + dessus" },
            { kHarmonyVocalStack3,     "Pile vocale (3 voix)" },
            { kHarmonyVocalStack4,     "Pile vocale (4 voix)" },
            { kHarmonyPowerChord,      "Power Chord" },
            { kHarmonyParallel3rd,     "Tierce parallele" },
            { kHarmonyDrone,           "Drone" },
            { kHarmonyUnison2,         "Unisson (2 voix)" },
            { kHarmonyUnisonOctaves4,  "Unisson + Octaves (4 voix)" },
            { kVoiceTypeUniversal,    "Universel" },
            { kVoiceTypeBass,         "Basse (E2-E4)" },
            { kVoiceTypeBaritone,     "Baryton (La2-La4)" },
            { kVoiceTypeTenor,        "Tenor (Do3-Do5)" },
            { kVoiceTypeAlto,         "Alto (Fa3-Fa5)" },
            { kVoiceTypeSoprano,      "Soprano (Do4-Do6)" },
            { kVoiceTypeLabel,        "Type de voix" },
            { kVoiceTypeRangeFormat,  "%s (%s-%s)" },
            { kTooltipVoiceType,       "Restreint la détection de hauteur à un type de voix. Universel (par défaut) convient à toutes les voix. Basse / Baryton / Ténor / Alto / Soprano rendent la détection plus juste sur ce registre. Le désesseur travaille aussi plus haut ou plus bas selon la voix." },
            { kLabelVoiceTypeMode,      "Mode de voix" },
            { kTooltipVoiceTypeMode,    "Qui possède le registre de voix.\n  Off      - Vous le réglez à la main, rien n'est mesuré.\n  Suggest  - L'étendue chantée est mesurée ; le registre adapté s'affiche et vous l'acceptez à la main.\n  Auto     - Le registre mesuré s'applique dès qu'il reste stable, et il s'élargit de nouveau quand la voix sort de sa plage. Tant que Auto est actif, la mesure décide." },
            { kVoiceTypeModeOff,        "Off" },
            { kVoiceTypeModeSuggest,    "Suggestion" },
            { kVoiceTypeModeAuto,       "Auto" },
            { kVoiceTypeDetectedFormat, "Détecté : %s" },
            { kLabelFormantStrategy,  "Strategie Formant" },
            { kTooltipFormantStrategy,  "Ce que la correction fait au timbre de la voix.\n  Subtle   - Touche à peine le timbre, le plus naturel.\n  Balanced - Garde un timbre clair et naturel.\n  Marked   - Modifie davantage le timbre, la correction s'entend plus.\n  Reactive - Suit plus vite le vibrato et les petites variations de hauteur.\n  Precise  - Décale seulement le timbre, sans coloration." },
            { kFormantStrategySubtle,   "Subtil" },
            { kFormantStrategyBalanced, "Equilibre" },
            { kFormantStrategyMarked,   "Marque" },
            { kFormantStrategyReactive, "Reactif" },
            { kFormantStrategyPrecise,  "Precis" },
            { kTooltipZoomIn,      "Zoom avant (plage etroite)" },
            { kTooltipZoomOut,     "Zoom arriere (plage large)" },
            { kTooltipScrollUp,    "Defiler vers le haut (aigus)" },
            { kTooltipScrollDown,  "Defiler vers le bas (graves)" },
            { kTooltipResetView,   "Reinitialiser zoom et defilement" },
            { kTooltipSnapToScale,    "Aligner les points sur les notes de la gamme" },
            { kTooltipSnapToGrid,     "Aligner les points sur la grille rythmique" },
            { kTooltipStepMode,       "Interpolation en escalier entre les notes" },
            { kTooltipClearAll,       "Effacer tous les points de courbe" },
            { kTooltipPresets,        "Gerer les presets de courbe" },
            { kTooltipMidiOut,        "Activer la sortie MIDI" },
            { kTooltipCorrection,     "Moderne = correction agressive. Transparent = plus doux, preserve les transitions. Hard = le snap le plus brut (sans lissage ni preservation de formant), pour l'effet hard tune." },
            { kTooltipHarmonyEn,      "Activer/desactiver la generation d'harmonie." },
            { kTooltipHarmonyFollow,   "Quand elle est active (par défaut), les voix d'harmonie suivent la voix principale : elles gardent son vibrato et son tempo et bougent avec elle, au lieu de rester bloquées sur la gamme. Quand elle est inactive, chaque note d'harmonie reste sur la gamme." },
            { kTooltipHarmonyGainMatch,  "Quand elle est active (par défaut), les voix d'harmonie sont baissées pour que le volume total reste celui de la voix seule, quel que soit le nombre de voix d'harmonie. La voix principale n'est pas touchée." },
            { kTooltipHarmonyAttack,  "Attaque d'harmonie : duree de fondu en entree par voix. Attaques d'harmonie plus douces et progressives. Quand la Noise Gate est active, l'attaque suit le gate." },
            { kTooltipHarmonyFormant, "Decalage de formant pour les voix d'harmonie (demi-tons)" },
            { kTooltipDoubleAmount,  "Double stéréo de la voix principale : une seconde copie, légèrement désaccordée et légèrement retardée, placée de l'autre côté. Fonctionne même sans harmonie." },
            { kTooltipDoubleEn,       "Activer/désactiver le double stéréo. La valeur est conservée quand il est éteint." },
            { kLabelDeesser,          "Désesseur" },
            { kTooltipDeesserEnable,  "Atténue les sibilantes (s, ch, t) de la voix principale corrigée. Éteint, la voix reste intacte." },
            { kTooltipDeesserAmount,  "Intensité du désesseur : il règle d'un seul geste le niveau de déclenchement et la profondeur. 0 % ne change rien, 100 % est le plus profond." },
            // Saturation : drive doux sur la sortie master. Le nommage reste drive / chaleur, jamais « bande ».
            { kLabelSaturation,          "Saturation" },
            { kTooltipSaturationEnable,   "Ajoute un drive doux à la voix : plus de mordant et de présence. Éteint, le signal reste intact." },
            { kTooltipSaturationDrive,   "Intensité du limiteur doux : 0 % est transparent, 100 % est le plus dur. Le niveau est maintenu automatiquement quand on le monte." },
            { kTooltipSaturationWarmth,  "Chaleur des harmoniques créées par le drive : 0 % les laisse brillantes, 100 % les arrondit." },
            { kTooltipDelayFeedback,     "Part de chaque écho renvoyée dans l'écho : 0 % donne une seule répétition, 100 % laisse les échos s'accumuler." },
            { kTooltipDelayDivision,     "Longueur de l'écho, en valeur de note synchronisée au tempo de l'hôte, de la plus courte à la plus longue : 1/8T, 1/8, 1/4T, 1/8D, 1/4, 1/2T, 1/4D, 1/2 et 1/2D de temps (D = pointée, T = triolet). Plus la valeur est courte, plus les répétitions sont rapprochées." },
            { kTooltipDelayMix,          "Part de l'écho dans le mix : 0 % laisse la voix sèche, 100 % ne laisse que l'écho." },
            { kTooltipDelayEn,           "Active/desactive l'écho : un écho synchronisé au tempo sur la voix, dont les répétitions alternent à gauche et à droite." },
            { kLabelSaturationDrive,     "Drive" },
            { kLabelSaturationWarmth,    "Chaleur" },
            // Delay captions. Division items are musical fractions and stay untranslated; the
            // feedback control is named "Retour", the standard French word for an echo return.
            { kLabelDelay,              "Délai" },
            { kLabelDelayDivision,      "Division" },
            { kLabelDelayMix,           "Mélange" },
            { kLabelDelayFeedback,      "Retour" },
            { kTooltipLeadReverbEn,    "Réverb du lead : on/off. Sur On, les deux réglages déjà positionnés sous le bouton (Room et Hall) s'appliquent tout de suite : ils partent d'un réglage prêt à chanter, donc tu peux chanter immédiatement. Sur Off, rien n'est envoyé : la voix reste totalement sèche." },
            { kTooltipHarmonyReverbEn, "Réverb des harmonies : on/off. Les voix d'harmonie ont leurs propres réglages Room et Hall, séparés de ceux du lead : la pile peut tenir dans un espace plus large que la voix principale." },
            { kTooltipLeadRoom,        "Quantité de lead envoyée dans la petite salle (environ 1,2 s de réverbération). Elle ajoute un espace proche et naturel ; la voix sèche reste à plein niveau, donc monter ce réglage ne baisse jamais la voix." },
            { kTooltipLeadHall,         "Quantité de lead envoyée dans le grand hall (environ 2,4 s). La voix garde son niveau et le hall ajoute seulement une queue derrière elle." },
            { kTooltipHarmonyRoom,     "Quantité d'harmonie envoyée dans la petite salle. Un peu suffit pour garder la pile dans le même espace proche que le lead." },
            { kTooltipHarmonyHall,     "Quantité d'harmonie envoyée dans le grand hall. La pile le supporte très bien : elle gagne de la taille sous le lead au lieu de le concurrencer." },
            { kTooltipReverbDucking,   "De combien la réverb s'efface quand tu chantes : à 0 elle ne bouge pas, à 100 % elle baisse jusqu'à 12 dB quand la voix est forte. Les paroles restent nettes sans qu'une porte coupe la queue. Le suivi se fait sur le lead corrigé, pas sur la noise gate." },
            { kTooltipLimiterEn,       "Limiteur de crête sur la sortie : il retient les crêtes au lieu de les faire crisper. Il n'ajoute aucun retard au signal." },
            { kTooltipOutputTrim,     "Trim de sortie en dB : le gain appliqué avant le limiteur. Il ajuste le niveau du plugin dans le mix sans toucher l'équilibre des harmonies." },
            { kTooltipOutputMeter,    "Barre : le niveau qui sort du plugin. Rouge : la réduction que le limiteur lui applique. Trim : votre trim de sortie." },
            { kTooltipFormant,        "Activer/desactiger le deplacement de formant." },
            { kTooltipFlexTune,       "Deadband en cents : les entrees dans cette plage ne sont pas corrigees." },
            { kTooltipHumanize,       "Fluctuations aleatoires de hauteur en cents, ajoutees lors de la correction." },
            { kTooltipVibrato,        "Preservation du vibrato (0-100 %) : corrige par rapport a la hauteur centrale lissee pour que la modulation survive tout en accordant la note a la gamme." },
            { kTooltipAttack,           "Lâche la correction sur les attaques de notes, pour garder l'attaque naturelle de chaque note." },
            { kTooltipAttackRelease,   "Relachement d'attaque (ms) : duree de la remontee de la correction apres une attaque." },
            { kTooltipKeySource,         "D'où vient la tonalité quand la détection est active : Auto (l'entrée est analysée), OpenVoxKey (la tonalité envoyée par l'application compagnon OpenVoxKey), ou Sidechain (l'entrée sidechain est analysée)." },
            { kTooltipKeyDetect,          "Détection tonalité/gamme : quand elle est active, la tonalité et la gamme sont détectées automatiquement. Source : Auto (l'entrée est analysée), OpenVoxKey (la tonalité envoyée par l'application compagnon OpenVoxKey), ou Sidechain (l'entrée sidechain est analysée). Quand elle est inactive, vous choisissez la tonalité et la gamme." },
            { kTooltipCompanionGroup,   "Lettre de groupe du companion. Doit correspondre a l'instance OpenVoxKey dont vous voulez recevoir la tonalite (A-D)." },
            { kTooltipToneColor,      "Couleur du ton pour les harmonies synthetisees." },
            { kTooltipAB,             "A/B : Cliquer pour basculer entre les slots A et B. Clic droit pour sauvegarder." },
            { kTooltipReset,          "Reinitialiser la position de lecture." },
            { kTooltipCheckUpdates,   "Verifier la derniere version d'OpenVoxTuner sur GitHub." },
            { kTooltipMorphDrag,      "Glisser pour morpher entre le slot A (gauche) et le slot B (droite).\nDouble-clic pour aller a 50%.\nClic droit pour les options." },
            { kTooltipMorphLabel,     "Morpher entre deux etats du plugin. Cliquer sur A ou B pour definir les slots, puis glisser le curseur." },
            { kTooltipResetTransportDetail, "Reinitialiser la position de lecture.\nReinitialise le decalage de la ligne temporelle (utile en Standalone / VST3 classique)." },
            { kTooltipBypassIcon,     "Bypass du traitement audio.\nLorsque active, l'audio passe sans correction." },
            { kTooltipMidiOutIcon,    "Activer la sortie MIDI" },
            { kTooltipMidiTarget,    "Activer la cible MIDI (suivi) : une note MIDI maintenue entree pilote la cible de correction (la voix est accordée a la note)." },
            { kTooltipMidiTargetIcon, "Activer la cible MIDI (suivi)" },
            { kTooltipPresetGallery,  "Ouvrir la galerie de presets" },
            { kTooltipMenuOptions,    "Options d'OpenVoxTuner" },
            { kTooltipDebugWindow,    "Ouvrir la fenetre de debug: journal MIDI, test attaque/relache" },
            { kTooltipUpdateAvailable, "Ouvrir la derniere version d'OpenVoxTuner." },
            { kTooltipUpdateReleases, "Ouvrir la page des versions d'OpenVoxTuner." },
            { kTooltipAbSlotA,        "Cliquer: charger le slot A. Clic droit: sauvegarder l'etat actuel." },
            { kTooltipAbSlotB,        "Cliquer: charger le slot B. Clic droit: sauvegarder l'etat actuel." },
            { kTooltipAutoScroll,     "Defiler automatiquement la vue de l'editeur pendant la lecture" },
            { kTooltipUndo,           "Annuler (Ctrl+Z)" },
            { kTooltipRedo,           "Refaire (Ctrl+Y)" },
            { kLabelUndo,             "Annuler" },
            { kLabelRedo,             "Refaire" },
            { kTooltipPluginPreset,      "Preset plugin" },
            { kTooltipPluginPresetPrev,  "Preset precedent" },
            { kTooltipPluginPresetNext,  "Preset suivant" },
            { kTooltipPluginPresetSave,  "Sauvegarder le preset plugin" },
            { kButtonPianoRoll,       "Piano Roll" },
            { kTooltipPianoRoll,      "Bascule la metaphore d'edition piano-roll (notes alignes sur les touches)" },
            { kLegendInput,           "Entree" },
            { kLegendOutput,          "Sortie" },
            { kLegendHarmony,         "Harm." },
            { kLegendScrollHint,      "Molette: Defiler" },
            { kLegendZoomHint,        "Ctrl+Moll: Zoom" },
            { kLegendInTune,          "accorde" },
            { kStatusChecking,        "Verification..." },
            { kStatusUpdateAvailable, "Mise a jour disponible" },
            { kStatusUpToDate,        "A jour" },
            { kStatusUpdateFailed,    "Echec de la verification" },
            { kStatusUpdatePrefix,    "Mise a jour " },
            { kHelpTitle,             "Raccourcis clavier et controles souris" },
            { kHelpCloseHint,         "Cliquer n'importe ou pour fermer" },
            { kHelpMouseWheel,        "Defiler verticalement (hauteur)" },
            { kHelpCtrlWheel,         "Zoom avant/arriere" },
            { kHelpClickDrag,         "Deplacer les points de courbe" },
            { kHelpDoubleClick,       "Ajouter un point de courbe" },
            { kHelpRightClick,        "Supprimer un point de courbe" },
            { kHelpCopy,              "Copier les points selectionnes" },
            { kHelpPaste,             "Coller les points copies" },
            { kHelpDelete,            "Supprimer les points selectionnes" },
            { kHelpUndo,              "Annuler" },
            { kHelpRedo,              "Refaire" },
            { kHelpToggleHelp,        "Afficher/masquer cette aide" },
            { kHelpScope,             "Les raccourcis s'appliquent dans l'editeur de courbe quand il a le focus" },
            { kDlgExport,             "Export" },
            { kDlgExportPng,          "Exporter la vue courante en PNG" },
            { kDlgExportNotFound,     "Impossible de trouver le composant a exporter." },
            { kDlgImageSaved,         "Image sauvegardee dans :\n" },
            { kDlgImageFailed,        "Echec de la sauvegarde de l'image." },
            { kDlgSavePreset,         "Sauvegarder le preset" },
            { kDlgSavePresetDesc,     "Sauvegarder la configuration de l'editeur de courbe comme preset personnalise." },
            { kDlgSavePluginPreset,    "Sauvegarder le preset plugin" },
            { kDlgSavePluginPresetDesc, "Sauvegarder la configuration actuelle du plugin comme preset personnalise." },
            { kDlgSave,               "Sauvegarder" },
            { kDlgInvalidName,        "Nom invalide" },
            { kDlgEmptyName,          "Le nom du preset ne peut pas etre vide." },
            { kDlgOverwrite,          "Ecraser le preset ?" },
            { kDlgOverwriteDesc,      "Un preset avec ce nom existe deja.\nL'ecraser ?" },
            { kDlgOverwriteBtn,       "Ecraser" },
            { kDlgPresetSaved,        "Preset sauvegarde" },
            { kDlgPresetSavedDesc,    "Preset personnalise sauvegardee :\n" },
            { kDlgSaveFailed,         "Echec de la sauvegarde" },
            { kDlgSaveFailedDesc,     "Impossible d'ecrire le fichier de preset." },
            { kDlgDeletePreset,       "Supprimer le preset ?" },
            { kDlgDeletePresetDesc,   "Supprimer ce preset personnalise definitivement ?\n" },
            { kDlgDelete,             "Supprimer" },
            { kDlgDeleteFailed,       "Echec de la suppression" },
            { kDlgDeleteFailedDesc,   "Impossible de supprimer le fichier de preset. Verifiez les permissions." },
            { kDlgPresetDeleted,      "Preset supprime" },
            { kDlgPresetDeletedDesc,  "Preset personnalise supprime :\n" },
            { kDlgMidiLearn,          "Apprentissage MIDI" },
            { kDlgMidiLearnDesc,      "Deplacer un controlleur MIDI pour l'assigner a ce parametre.\nAppuyer sur Echap pour annuler." },
            { kDlgOk,                 "OK" },
            { kDlgDelete_,            "Supprimer" },
            { kMidiLearnSpeed,        "Vitesse" },
            { kMidiLearnAmount,       "Intensite" },
            { kMidiLearnFormant,      "Formant" },
            { kMidiLearnLeadRoom,      "Salle lead" },
            { kMidiLearnLeadHall,      "Hall lead" },
            { kMidiLearnHarmonyRoom,   "Salle harmonies" },
            { kMidiLearnHarmonyHall,   "Hall harmonies" },
            { kMidiLearnReverbDucking, "Ducking réverb" },
            { kMidiLearnOutputTrim,   "Trim sortie" },
            { kMidiLearnFlexTune,     "FlexTune" },
            { kMidiLearnHumanize,     "Humaniser" },
            { kMidiLearnVibrato,       "Vibrato" },
            { kMidiLearnAttack,         "Attaque" },
            { kMidiLearnAttackRelease,  "Rel attaque" },
            { kMidiLearnHarmonyGain,  "Gain harmonie" },
            { kMidiLearnHarmonyBlend, "Mixage harmonie" },
            { kMidiLearnHarmonyTone,  "Timbre harmonie" },
            { kMidiLearnDelayMix,     "Mix délai" },
            { kFrameTitleCorrection,   "Correction" },
            { kFrameTitleKeyScale,     "Tonalité et gamme" },
            { kFrameTitleEffects,      "Effets" },
            { kFrameTitleReverb,       "Réverbération" },
            { kFrameTitleHarmony,      "Harmonie" },
            { kHintScrollZoom,        "Molette: Defiler | " },
            { kHintZoom,              "+Molette: Zoom" },
            { kHintAddPoint,          "Double-clic: Ajouter point | Clic droit: Presets de courbe" },
            { kHintLiveMode,          "Mode Live : basculer sur l'Editeur de courbe pour modifier" },
        };

        static const std::unordered_map<std::string, const char*> german = {
            { kMenuTheme,          "Thema" },
            { kMenuDarkTheme,      "Dunkles Thema" },
            { kMenuLightTheme,     "Helles Thema" },
            { kMenuCleanCurves,    "Kurven löschen" },
            { kMenuResetPlayhead,  "Playhead zurücksetzen" },
            { kMenuLanguage,       "Sprache" },
            { kMenuLatency,        "Latenz" },
            { kMenuMidiOut,        "MIDI-Ausgabe" },
            { kMenuMidiTarget,     "Tuning folgt MIDI-Eingang" },
            { kMenuTuningType,     "Stimmungsmodus" },
            { kMenuModern,         "Modern" },
            { kMenuTransparent,    "Transparent" },
            {kMenuPitchDetection, "Tonhoenerkennung" },
            { kMenuFormantMode,    "Formant Modus" },
            { kMenuFormantLegacy,  "Legacy" },
            { kMenuFormantMulti,   "MultiFormant" },
            { kMenuCheckUpdates,   "Nach Updates suchen" },
            { kMenuResetDefault,   "Auf Standard zuruecksetzen" },
            { kMenuBypass,         "Bypass" },
            { kMenuExportImage,    "Als Bild exportieren..." },
            { kMenuInterface,     "Schnittstelle" },
            { kMenuAdvanced,      "Erweitert" },
            { kMenuAudioMidiSetup, "Audio-/MIDI-Einstellungen" },
            { kMenuLowLatency,     "Niedrige Latenz" },
            { kMenuQuality,        "Qualitaet" },
            { kMenuSafe,           "Sicher" },
            { kMenuDirectMonitoring, "Direktueberwachung" },
            { kMenuLatencyFast,    "Schnell" },
            { kMenuLatencyStandard, "Standard" },
            { kMenuLatencyHigh,    "Hohe Qualitaet" },
            { kMenuYinActive,      "YIN (aktiv)" },
            { kMenuShowWaveform,   "Wellenform anzeigen" },
            { kMenuWaveformDisplay, "Wellenform-Anzeige" },
            { kMenuWaveformLine,   "Linie" },
            { kMenuWaveformMirror, "Spiegelung" },
            { kMenuWaveformSpectral, "Spektral" },
            { kMenuMidiLearn,      "MIDI-Lernen" },
            { kMenuChordDetection, "Akkorderkennung" },
            { kMenuKeyboardShortcuts, "Keyboard Shortcuts" },
            { kMenuConfirmReset,   "Zuruecksetzen bestaetigen" },
            { kMenuGuidedTour, "Geführte Tour" },
            { kTourBack, "Zurück" },
            { kTourNext, "Weiter" },
            { kTourFinish, "Fertig" },
            { kTourSkip, "Überspringen" },
            { kTourStep1Title, "Live hören oder Kurve bearbeiten" },
            { kTourStep1Body, "Mit diesem Umschalter wechseln Sie zwischen dem Live-Modus, in dem Sie singen und die Korrektur hören, und dem Curve Editor, in dem Sie die Korrektur selbst zeichnen." },
            { kTourStep2Title, "Tonart und Skala" },
            { kTourStep2Body, "Wählen Sie hier Tonart und Skala Ihres Songs. Mit aktivierter Erkennung findet OpenVoxTuner sie aus Ihrem Gesang oder dem Sidechain." },
            { kTourStep3Title, "Speed und Amount" },
            { kTourStep3Body, "Diese beiden Regler sind das Herz der Korrektur: Speed steuert, wie schnell die Tonhöhe zur Skala gezogen wird, Amount ihre Stärke. Der Schalter daneben wählt den Korrekturcharakter." },
            { kTourStep4Title, "Harmonien" },
            { kTourStep4Body, "Schalten Sie die Harmonien ein und wählen Sie, wie die Harmoniestimmen Ihrem Gesang folgen – von einer einzelnen Terz bis zu vollen Akkorden mit bis zu 22 Varianten." },
            { kTourStep5Title, "Curve Editor und Importe" },
            { kTourStep5Body, "Hier können Sie die Korrektur von Hand zeichnen und die erkannte Kurve Note für Note anpassen. Sie können auch eine MIDI- oder Audiodatei irgendwo auf dem Editor ablegen, um ihre gesungenen Noten in eine Kurve zu verwandeln." },
            { kMenuCancel,         "Abbrechen" },
            { kMenuDebugWindow,    "Debug-Fenster" },
            { kMenuMorphSetSource, "Quelle setzen (Aktuell)" },
            { kMenuMorphSetTargetA, "Ziel aus A/B Slot A setzen" },
            { kMenuMorphSetTargetB, "Ziel aus A/B Slot B setzen" },
            { kMenuMorphAtoB,      "Morph A -> B" },
            { kMenuMorphUndo,      "Morph rueckgaengig" },
            { kMenuMorphReset,     "Morph zuruecksetzen" },
            { kMenuSavePresetAs,   "Preset speichern unter..." },
            { kMenuDeletePreset,   "Loeschen..." },
            { kMenuFactory,        "Werkseinstellung" },
            { kMenuCustom,         "Benutzerdefiniert" },
            { kMenuSavePluginPresetAs, "Plugin-Preset speichern unter..." },
            { kMenuDeletePluginPreset, "Loschen..." },
            { kMenuCurvePresets,   "Kurven-Presets" },
            { kMenuAutoScroll,     "Auto-Scroll" },
            { kMenuPresetGallery,  "Preset-Galerie" },
            { kMenuShowInputTrace, "Eingangsspur anzeigen" },
            { kMenuShowHarmoniesTrace, "Harmoniespur anzeigen" },
            { kMenuLoopPlayhead,   "Playhead-Schleife (Takte)" },
            { kMenuImportMidi,    "MIDI importieren..." },
            { kMenuTooltipDelay,   "Tooltip-Verzoegerung" },
            { kLabelTooltipDelaySlow,   "Langsam" },
            { kLabelTooltipDelayNormal, "Normal" },
            { kLabelTooltipDelayFast,   "Schnell" },
            { kMenuTempo,          "Tempo" },
            { kMidiDialogTitle,    "MIDI importieren" },
            { kMidiErrorCannotOpen, "MIDI-Datei kann nicht geoeffnet werden." },
            { kMidiErrorInvalid,   "Ungueltiges MIDI-Dateiformat." },
            { kMidiErrorTooFew,    "Die MIDI-Datei enthaelt weniger als 2 Noten." },
            { kMidiErrorWrongTab,  "Bitte wechseln Sie zuerst zum Kurven-Editor-Tab, um MIDI-Dateien zu importieren." },
            { kMidiStrategy,       "Strategie:" },
            { kMidiChannel,        "Kanal:" },
            { kMidiStrategyHighest, "Hoechste Note (Hauptmelodie)" },
            { kMidiStrategyLowest,  "Tiefste Note (Basslinie)" },
            { kMidiStrategyLoudest, "Laeuteste Note (nach Velocity)" },
            { kMidiStrategyChannel, "Bestimmter MIDI-Kanal" },
            { kMidiBtnImport,      "Importieren" },
            { kMenuImportAudio,    "Audio importieren..." },
            { kAudioDialogTitle,   "Audio importieren" },
            { kAudioErrorWrongTab, "Bitte wechseln Sie zuerst zum Kurven-Editor-Tab, um Audiodateien zu importieren." },
            { kAudioErrorNoNotes,  "In dieser Audiodatei wurde keine gesungene Tonhoehe erkannt." },
            { kAudioErrorTooFew,   "Die Audiodatei enthaelt weniger als 2 erkannte Noten." },
            { kAudioDuration,      "Dauer:" },
            { kAudioSampleRate,    "Abtastrate:" },
            { kAudioChannels,      "Kanaele:" },
            { kAudioNotesDetected, "Erkannte Noten:" },
            { kAudioSnapToScale,   "Auf Skala einrasten" },
            { kAudioFormatsHint,   "Unterstuetzte Formate: WAV, AIFF, FLAC, OGG (MP3 wird nicht unterstuetzt)." },
            { kAudioBtnImport,     "Importieren" },
            { kTooltipCurveOptions, "Kurveneditor-Optionen" },
            { kTooltipPlay,        "Wiedergabe (Standalone-Zeitleiste starten)" },
            { kTooltipStop,        "Stopp (Standalone-Zeitleiste zum Bearbeiten einfrieren)" },
            { kTooltipRewind,      "Zum Anfang (Playhead zuruecksetzen)" },
            { kTabLive,            "Live" },
            { kTabCurveEditor,     "Kurveneditor" },
            { kLabelSpeed,         "Geschw. (ms)" },   // the caption is a 9 pt smallcaps strip 86 px wide: "Geschwindigkeit (ms)" is 98 px, so the German caption takes the standard abbreviation
            { kLabelAmount,        "Intensitaet" },
            { kLabelScale,         "Tonleiter" },
            { kLabelRoot,          "Grundton" },
            { kLabelKeySource,     "Tonquelle" },
            { kLabelCompanionGroup, "Gruppe" },
            { kLabelKeyDetect,      "Tonart/Erkennung" },
            { kLabelVolume,        "Lautstaerke" },
            { kLabelBlend,         "Mischung" },
            { kTooltipSpeed,        "Korrekturgeschwindigkeit in Millisekunden. Niedriger = schnellere Tonhohenverfolgung." },
            { kTooltipAmount,       "Korrekturmenge (0 % = natuerlich, 100 % = vollstaendig zur Zieltonhoehe korrigiert)." },
            { kTooltipAdvanced,      "Erweiterte Korrektur-Regler (Humanize, Vibrato) ein-/ausblenden." },
            { kTooltipVolume,       "Ausgabelautstaerke der Harmoniestimmen." },
            { kTooltipBlend,        "Balance zwischen Hauptgesang und erzeugten Harmoniestimmen." },
            { kLabelFlex,          "Flex" },
            { kLabelHumanize,      "Humanisieren" },
            { kLabelVibrato,       "Vibrato" },
            { kLabelAttackBtn,     "Attacke" },
            { kLabelAttackRelease, "Rel" },
            { kLabelFormant,       "Formant" },
            { kLabelReverb,        "Reverb" },
            { kLabelMix,           "Mix" },
            { kLabelHarmony,       "Harmonie" },
            { kLabelFormantMode,   "Formant-Modus" },
            { kLabelFormantLegacy,  "Legacy" },
            { kLabelFormantMulti,   "Multi-Formant" },
            { kLabelCorrectionMode, "Korrekturmodus" },
            { kLabelModern,         "Modern" },
            { kLabelTransparent,    "Transparent" },
            { kLabelBypass,         "Bypass" },
            { kLabelMidiOut,        "MIDI-Ausgabe" },
            { kLabelUseVoice,       "Stimme verwenden" },
            { kLabelSnap,           "An Tonleiter einrasten" },
            { kLabelSnapGrid,       "Am Raster einrasten" },
            { kLabelStepMode,       "Schrittmodus" },
            { kLabelClear,          "Loeschen" },
            { kLabelPresets,        "Presets" },
            { kLabelHelp,           "Hilfe" },
            { kLabelUpdates,        "Updates" },
            { kUseVoice,            "Stimme verwenden" },
            { kLabelHarmonyBtn,     "Harmonie" },
            { kLabelHarmonyFollow,  "Lead folgen" },
            { kLabelHarmonyGainMatch, "Gain Match" },
            { kLabelFormantBtn,     "Formant" },
            { kLabelNoiseGate,   "Gate" },
            { kTooltipNoiseGate, "Rauschtor fuer Audieingang aktivieren/deaktivieren." },
            { kLabelUpwardComp,     "Compress" },
            { kTooltipUpwardCompEn,  "Aktiviert/deaktiviert den Upward-Kompressor: hebt die leisen Passagen der Stimme an, damit die Korrektur gleichmaessig bleibt." },
            { kTooltipEffectsMore, "Formant und De-Esser anzeigen" },
            { kTooltipHarmonyMore, "Harmony-Regler (Volume, Blend, Formant, Attack) ein-/ausblenden" },
            { kTooltipReverbMore, "Harmonie-Spalte und Ducking-Menge ein-/ausblenden; die Lead-Spalte bleibt sichtbar." },
            { kTooltipUpwardCompAmount, "Staerke der Upward-Kompression auf leisen Passagen." },
            { kLabelThreshold,   "Schwelle" },
            { kTooltipThreshold, "Rauschtor-Schwelle in dB. Signale unter diesem Wert werden unterdrueckt." },
            { kLabelReverbBtn,      "Lead" },          // the -Hall suffix is gone: the room is named for its voice
            { kLabelPadReverbBtn,   "Harmonie" },
            { kLabelRoom,           "Raum" },
            { kLabelHall,           "Hall" },

            { kLabelDuckBtn,        "Ducking" },
            { kLabelLimiterBtn,     "Limit" },
            { kLabelDouble,         "Doubler" },
            { kLabelTone,           "Klangfarbe" },
            { kLabelModernBtn,      "Modern" },
            { kLabelTransparentBtn, "Transparent" },
            { kLabelHardTune,       "Hard" },
            { kLabelMidiTargetBtn,  "MIDI ZIEL" },
            { kLabelMidiFollowBadge, "FOLGT MIDI-EINGANG" },
            { kLabelDebug,          "Debug" },
            { kLabelAutoScroll,     "Auto-Scroll" },
            { kLabelMeasures,       "Takte" },
            { kLabelMorph,          "Morph" },
            { kLabelCpu,            "CPU " },
            { kLabelMeterGr,        "GR" },
            { kLabelMeterTrim,      "TRIM" },
            { kScaleChromatic,        "Chromatisch" },
            { kScaleMajor,            "Dur" },
            { kScaleMelodicMinor,     "Melodisch Moll" },
            { kScaleHarmonicMinor,    "Harmonisch Moll" },
            { kScaleNaturalMinor,     "Natuerlich Moll" },
            { kScaleMajorPentatonic,  "Major Pentatonik" },
            { kScaleMinorPentatonic,  "Minor Pentatonik" },
            { kScaleBlues,            "Blues" },
            { kScaleDorian,           "Dorisch" },
            { kScalePhrygian,         "Phrygisch" },
            { kScaleLydian,           "Lydisch" },
            { kScaleMixolydian,       "Mixolydisch" },
            { kScaleLocrian,          "Lokrisch" },
            { kScaleCustom,           "Benutzerdefiniert" },
            { kHarmonyNone,            "Keine" },
            { kHarmony3rdBelow,        "Terz unten" },
            { kHarmony3rdAbove,        "Terz oben" },
            { kHarmony3rdBelowAbove,   "Terz unten + oben" },
            { kHarmony4thBelow,        "Quarte unten" },
            { kHarmony4thAbove,        "Quarte oben" },
            { kHarmony4thBelowAbove,   "Quarte unten + oben" },
            { kHarmony5thBelow,        "Quinte unten" },
            { kHarmony5thAbove,        "Quinte oben" },
            { kHarmony5thBelowAbove,   "Quinte unten + oben" },
            { kHarmony3rdBelow5thAbove, "Terz unten + Quinte oben" },
            { kHarmony5thBelow3rdAbove, "Quinte unten + Terz oben" },
            { kHarmonyOctaveBelow,     "Oktave unten" },
            { kHarmonyOctaveAbove,     "Oktave oben" },
            { kHarmonyOctaveBelowAbove, "Oktave unten + oben" },
            { kHarmonyVocalStack3,     "Vocal-Stack (3 Stimmen)" },
            { kHarmonyVocalStack4,     "Vocal-Stack (4 Stimmen)" },
            { kHarmonyPowerChord,      "Power Chord" },
            { kHarmonyParallel3rd,     "Terz parallel" },
            { kHarmonyDrone,           "Drone" },
            { kHarmonyUnison2,         "Unisono (2 Stimmen)" },
            { kHarmonyUnisonOctaves4,  "Unisono + Oktaven (4 Stimmen)" },
            { kVoiceTypeUniversal,    "Universal" },
            { kVoiceTypeBass,         "Bass (E2-E4)" },
            { kVoiceTypeBaritone,     "Bariton (A2-A4)" },
            { kVoiceTypeTenor,        "Tenor (C3-C5)" },
            { kVoiceTypeAlto,         "Alt (F3-F5)" },
            { kVoiceTypeSoprano,      "Sopran (C4-C6)" },
            { kVoiceTypeLabel,        "Stimmtyp" },
            { kVoiceTypeRangeFormat,  "%s (%s-%s)" },
            { kTooltipVoiceType,       "Beschraenkt die Tonhohenerkennung auf eine Stimmlage. Universal (Standard) passt zu jeder Stimme. Bass / Bariton / Tenor / Alt / Sopran machen die Erkennung in diesem Register genauer. Der De-Esser arbeitet entsprechend hoeher oder tiefer." },
            { kLabelVoiceTypeMode,      "Stimmtyp-Modus" },
            { kTooltipVoiceTypeMode,    "Wer den Stimmtyp festlegt.\n  Off      - Sie stellen ihn manuell ein, es wird nichts gemessen.\n  Suggest  - Die gesungene Lage wird gemessen und der passende Stimmtyp angezeigt; Sie uebernehmen ihn manuell.\n  Auto     - Der gemessene Stimmtyp wird angewendet, sobald er stabil bleibt, und erweitert sich wieder, wenn die Stimme seine Lage verlaesst. Wahrend Auto aktiv ist, entscheidet die Messung." },
            { kVoiceTypeModeOff,        "Aus" },
            { kVoiceTypeModeSuggest,    "Vorschlag" },
            { kVoiceTypeModeAuto,       "Auto" },
            { kVoiceTypeDetectedFormat, "Erkannt: %s" },
            { kLabelFormantStrategy,  "Formant-Strategie" },
            { kTooltipFormantStrategy,  "Wie stark die Korrektur den Klang der Stimme veraendert.\n  Subtle   - Aendert den Klang kaum, am natuerlichsten.\n  Balanced - Haelt den Klang klar und natuerlich.\n  Marked   - Veraendert den Klang staerker, die Korrektur ist deutlicher zu hoeren.\n  Reactive - Folgt Vibrato und kleinen Tonhoehenbewegungen schneller.\n  Precise  - Verschiebt nur den Klang, ohne ihn zu faerben." },
            { kFormantStrategySubtle,   "Subtil" },
            { kFormantStrategyBalanced, "Ausgeglichen" },
            { kFormantStrategyMarked,   "Markant" },
            { kFormantStrategyReactive, "Reaktiv" },
            { kFormantStrategyPrecise,  "Praezise" },
            { kTooltipZoomIn,      "Hineinzoomen (schmaeler Bereich)" },
            { kTooltipZoomOut,     "Herauszoomen (breiterer Bereich)" },
            { kTooltipScrollUp,    "Nach oben scrollen (hoehere Toene)" },
            { kTooltipScrollDown,  "Nach unten scrollen (tiefere Toene)" },
            { kTooltipResetView,   "Zoom und Scroll zuruecksetzen" },
            { kTooltipSnapToScale,    "Kurvenpunkte an Tonleiter einrasten" },
            { kTooltipSnapToGrid,     "Kurvenpunkte am Raster einrasten" },
            { kTooltipStepMode,       "Treppen-Interpolation" },
            { kTooltipClearAll,       "Alle Kurvenpunkte loeschen" },
            { kTooltipPresets,        "Kurven-Presets verwalten" },
            { kTooltipMidiOut,        "MIDI-Ausgabe aktivieren" },
            { kTooltipMidiTarget,    "MIDI-Ziel aktivieren (Follow): Eine gehaltene MIDI-Note steuert das Korrekturziel (die Stimme wird zum Ton gezielt)." },
            { kTooltipMidiTargetIcon, "MIDI-Ziel aktivieren (Follow)" },
            { kTooltipCorrection,     "Modern = aggressive Korrektur. Transparent = sanfter, Uebergaenge erhalten. Hard = der roheste Snap (ohne Glaettung, ohne Formanterhalt), fuer den Hard-Tune-Effekt." },
            { kTooltipHarmonyEn,      "Harmonieerzeugung aktivieren/deaktivieren." },
            { kTooltipHarmonyFollow,   "Wenn aktiv (Standard), folgen die Harmoniestimmen der Leitstimme: Vibrato und Timing bleiben erhalten, und sie bewegen sich mit ihr, statt an der Tonleiter zu kleben. Wenn inaktiv, bleibt jede Harmonienote auf der Tonleiter." },
            { kTooltipHarmonyGainMatch,  "Wenn aktiv (Standard), werden die Harmoniestimmen abgesenkt, damit die Gesamtlautstaerke bei der Stimme allein bleibt, egal wie viele Harmoniestimmen aktiv sind. Die Stimme selbst bleibt unveraendert." },
            { kTooltipHarmonyAttack,  "Harmonie-Attack: Einblendedauer pro Stimme. Sanfter, progressiverer Harmonieeinsatz. Wenn die Noise Gate aktiv ist, folgt der Attack dem Gate." },
            { kTooltipHarmonyFormant, "Formantverschiebung fuer Harmoniestimmen (Halbtoene)" },
            { kTooltipDoubleAmount,  "Stereo-Doubler der Hauptstimme: eine zweite Kopie, leicht verstimmt und leicht verzoegert, auf der anderen Seite. Funktioniert auch ohne Harmonie." },
            { kTooltipDoubleEn,       "Doubler-Effekt aktivieren/deaktivieren. Der Wert bleibt beim Ausschalten erhalten." },
            { kLabelDeesser,          "De-Esser" },
            { kTooltipDeesserEnable,  "Dämpft die Zischlaute (s, sch, t) der korrigierten Hauptstimme. Beim Ausschalten bleibt die Stimme unberührt." },
            { kTooltipDeesserAmount,  "Intensität des De-Essers: Auslösungspegel und Tiefe werden in einem Zug geregelt. 0 % ändert nichts, 100 % ist die tiefste Reduktion." },
            // Saturation: sanfter Drive auf dem Master-Ausgang. Die Benennung bleibt Drive / Wärme, niemals «Band».
            { kLabelSaturation,          "Sättigung" },
            { kTooltipSaturationEnable,   "Legt sanften Drive auf die Stimme: mehr Durchsetzung und Praesenz. Beim Ausschalten bleibt das Signal unberuehrt." },
            { kTooltipSaturationDrive,   "Wie stark der weiche Clipper arbeitet: 0 % ist transparent, 100 % ist am härtesten. Der Pegel wird beim Hochregeln automatisch gehalten." },
            { kTooltipSaturationWarmth,  "Wärme der vom Drive erzeugten Obertöne: 0 % lässt sie hell, 100 % rundet sie ab." },
            { kTooltipDelayFeedback,     "Wie viel jedes Echos zurueck in das Delay gespeist wird: 0 % ergibt eine Wiederholung, 100 % lassen sich die Echos aufbauen." },
            { kTooltipDelayDivision,     "Laenge des Echos als Notenwert im Tempo des Hosts, kuerzeste zuerst: 1/8T, 1/8, 1/4T, 1/8D, 1/4, 1/2T, 1/4D, 1/2 und 1/2D Schlag (D = punktiert, T = Triole). Je kuerzer der Wert, desto dichter die Wiederholungen." },
            { kTooltipDelayMix,          "Wie viel Echo beigemischt wird: 0 % laesst die Stimme trocken, 100 % ist nur das Echo." },
            { kTooltipDelayEn,           "Aktiviert/deaktiviert das Delay: ein tempo-synchrones Echo auf der Stimme, dessen Wiederholungen abwechselnd links und rechts liegen." },
            { kLabelSaturationDrive,     "Drive" },
            { kLabelSaturationWarmth,    "Wärme" },
            // Delay captions. Division items are musical fractions and stay untranslated.
            { kLabelDelay,              "Delay" },
            { kLabelDelayDivision,      "Teilung" },
            { kLabelDelayMix,           "Mix" },
            { kLabelDelayFeedback,      "Feedback" },
            { kTooltipLeadReverbEn,    "Lead-Reverb ein/aus. Bei „Ein“ gelten sofort die beiden darunter eingestellten Mengen (Raum und Hall): sie starten auf einer fertigen Balance, du kannst also direkt singen. Bei „Aus“ wird nichts gesendet, die Stimme bleibt völlig trocken." },
            { kTooltipHarmonyReverbEn, "Harmonie-Reverb ein/aus. Die Harmoniestimmen haben eigene Raum- und Hall-Mengen, getrennt vom Lead: der Stapel kann in einem größeren Raum stehen als die Hauptstimme." },
            { kTooltipLeadRoom,        "Wie viel vom Lead in den kurzen Raum geht (ca. 1,2 s Nachhall). Er fügt einen nahen, natürlichen Raum hinzu; die trockene Stimme bleibt auf vollem Pegel, lauter stellen macht die Stimme also nie leiser." },
            { kTooltipLeadHall,         "Wie viel vom Lead in den langen Hall geht (ca. 2,4 s). Die Stimme behält ihren Pegel, der Hall haengt nur eine Fahne dahinter." },
            { kTooltipHarmonyRoom,     "Wie viel von den Harmoniestimmen in den kurzen Raum geht. Ein wenig hält den Stapel im gleichen nahen Raum wie den Lead." },
            { kTooltipHarmonyHall,     "Wie viel von den Harmoniestimmen in den langen Hall geht. Der Stapel verträgt das gut: er gewinnt Größe unter dem Lead, statt mit ihm zu konkurrieren." },
            { kTooltipReverbDucking,   "Wie weit der Raum beim Singen zurückgeht: bei 0 bleibt er, wie er ist, bei 100 % fällt er bis zu 12 dB ab, wenn die Stimme laut ist. Die Wörter bleiben klar, ohne dass ein Gate die Fahne abschneidet. Gesteuert wird vom korrigierten Lead, nicht vom Noise Gate." },
            { kTooltipLimiterEn,       "Peak-Limiter am Ausgang: Er haelt Peaks zurueck, statt sie ins Clipping laufen zu lassen. Er verursacht keine zusaetzliche Verzoegerung." },
            { kTooltipOutputTrim,     "Output-Trim in dB: die Verstärkung vor dem Limiter. Passt das Plugin in den Mix an, ohne die Harmonie-Balance zu ändern." },
            { kTooltipOutputMeter,    "Balken: der Pegel, der das Plugin verlässt. Rot: wie weit der Limiter ihn absenkt. Trim: dein Output-Trim." },
            { kTooltipFormant,        "Formantenverschiebung aktivieren/deaktivieren." },
            { kTooltipFlexTune,       "Deadband in Cents: Eingaenge in diesem Bereich werden nicht korrigiert." },
            { kTooltipHumanize,       "Zufaellige Tonhoehen-Schwankungen in Cents bei Korrektur." },
            { kTooltipVibrato,        "Vibrato-Erhaltung (0-100 %): Korrektur gegen den geglaetteten Mittelton, damit die Vibrato-Modulation erhalten bleibt, waehrend die Note zur Skala greift." },
            { kTooltipAttack,           "Laesst die Korrektur bei Noteinsaetzen nach, damit der natuerliche Anschlag jeder Note erhalten bleibt." },
            { kTooltipAttackRelease,   "Attacken-Release (ms): wie lange die Korrektur nach einem Einsatz wieder voll ansteigt." },
            { kTooltipKeySource,         "Woher der Ton kommt, wenn die Erkennung aktiv ist: Auto (der Eingang wird analysiert), OpenVoxKey (der Ton der OpenVoxKey-Begleit-App) oder Sidechain (der Sidechain-Eingang wird analysiert)." },
            { kTooltipKeyDetect,          "Tonart-/Skalenerkennung: wenn aktiv, werden Tonart und Skala automatisch erkannt. Quelle: Auto (der Eingang wird analysiert), OpenVoxKey (der Ton der OpenVoxKey-Begleit-App) oder Sidechain (der Sidechain-Eingang wird analysiert). Wenn inaktiv, waehlen Sie Tonart und Skala selbst." },
            { kTooltipCompanionGroup,   "Companion-Gruppenbuchstabe. Muss mit der OpenVoxKey-Instanz uebereinstimmen, von der die Tonart empfangen werden soll (A-D)." },
            { kTooltipToneColor,      "Tonfarbe fuer Synthesizer-Harmonien." },
            { kTooltipAB,             "A/B: Klicken zum Umschalten zwischen Slot A und B. Rechtsklick zum Speichern." },
            { kTooltipReset,          "Wiedergabeposition zuruecksetzen." },
            { kTooltipCheckUpdates,   "Neueste OpenVoxTuner-Version auf GitHub pruefen." },
            { kTooltipMorphDrag,      "Ziehen, um zwischen Slot A (links) und Slot B (rechts) zu morphen.\nDoppelklick zum Einrasten auf 50%.\nRechtsklick fuer Optionen." },
            { kTooltipMorphLabel,     "Zwischen zwei Plugin-Zustaenden morphen. A oder B klicken, dann Schieberegler ziehen." },
            { kTooltipResetTransportDetail, "Wiedergabeposition zuruecksetzen.\nSetzt den internen Zeitleisten-Offset zurueck (nuetzlich in Standalone / klassischem VST3)." },
            { kTooltipBypassIcon,     "Audioverarbeitung umgehen.\nWenn aktiviert, wird Audio ohne Korrektur durchgelassen." },
            { kTooltipMidiOutIcon,    "MIDI-Ausgabe aktivieren" },
            { kTooltipMenuOptions,    "OpenVoxTuner-Optionen" },
            { kTooltipDebugWindow,    "Debug-Fenster oeffnen: MIDI-Log, Angriff/Release-Test" },
            { kTooltipUpdateAvailable, "Neueste OpenVoxTuner-Version oeffnen." },
            { kTooltipUpdateReleases, "OpenVoxTuner-Releases-Seite oeffnen." },
            { kTooltipAbSlotA,        "Klicken: Slot A laden. Rechtsklick: Aktuellen Zustand speichern." },
            { kTooltipAbSlotB,        "Klicken: Slot B laden. Rechtsklick: Aktuellen Zustand speichern." },
            { kTooltipAutoScroll,     "Editor-Ansicht waehrend der Wiedergabe automatisch scrollen" },
            { kTooltipPresetGallery,  "Preset-Galerie oeffnen" },
            { kTooltipUndo,           "Rueckgaengig (Ctrl+Z)" },
            { kTooltipRedo,           "Wiederholen (Ctrl+Y)" },
            { kLabelUndo,             "Rueckgaengig" },
            { kLabelRedo,             "Wiederholen" },
            { kTooltipPluginPreset,      "Plugin-Preset" },
            { kTooltipPluginPresetPrev,  "Vorheriger Preset" },
            { kTooltipPluginPresetNext,  "Naechster Preset" },
            { kTooltipPluginPresetSave,  "Plugin-Preset speichern" },
            { kButtonPianoRoll,       "Piano-Roll" },
            { kTooltipPianoRoll,      "Aktiviert die Piano-Roll-Bearbeitung (Noten an die Tastenreihen gerastet)" },
            { kLegendInput,           "Eingang" },
            { kLegendOutput,          "Ausgang" },
            { kLegendHarmony,         "Harm." },
            { kLegendScrollHint,      "Rad: Scrollen" },
            { kLegendZoomHint,        "Strg+Rad: Zoom" },
            { kLegendInTune,          "stimmt" },
            { kStatusChecking,        "Pruefen..." },
            { kStatusUpdateAvailable, "Update verfuegbar" },
            { kStatusUpToDate,        "Auf dem neuesten Stand" },
            { kStatusUpdateFailed,    "Update-Pruefung fehlgeschlagen" },
            { kStatusUpdatePrefix,    "Update " },
            { kHelpTitle,             "Tastaturkurzbefehle und Maussteuerung" },
            { kHelpCloseHint,         "Irgendwo klicken zum Schliessen" },
            { kHelpMouseWheel,        "Vertikal scrollen (Tonhoehe)" },
            { kHelpCtrlWheel,         "Zoom rein/raus" },
            { kHelpClickDrag,         "Kurvenpunkte verschieben" },
            { kHelpDoubleClick,       "Neuen Kurvenpunkt hinzufuegen" },
            { kHelpRightClick,        "Kurvenpunkt loeschen" },
            { kHelpCopy,              "Ausgewaehlte Punkte kopieren" },
            { kHelpPaste,             "Kopierte Punkte einfuegen" },
            { kHelpDelete,            "Ausgewaehlte Punkte loeschen" },
            { kHelpUndo,              "Rueckgaengig" },
            { kHelpRedo,              "Wiederholen" },
            { kHelpToggleHelp,        "Diese Hilfe ein-/ausblenden" },
            { kHelpScope,             "Kurzbefehle gelten im Kurveneditor bei Fokus" },
            { kDlgExport,             "Export" },
            { kDlgExportPng,          "Aktuelle Ansicht als PNG exportieren" },
            { kDlgExportNotFound,     "Zu exportierende Komponente nicht gefunden." },
            { kDlgImageSaved,         "Bild gespeichert unter:\n" },
            { kDlgImageFailed,        "Bildspeicherung fehlgeschlagen." },
            { kDlgSavePreset,         "Preset speichern" },
            { kDlgSavePresetDesc,     "Aktuelle Kurveneditor-Konfiguration als benutzerdefiniertes Preset speichern." },
            { kDlgSavePluginPreset,    "Plugin-Preset speichern" },
            { kDlgSavePluginPresetDesc, "Aktuelle Plugin-Konfiguration als benutzerdefiniertes Preset speichern." },
            { kDlgSave,               "Speichern" },
            { kDlgInvalidName,        "Ungueltiger Name" },
            { kDlgEmptyName,          "Preset-Name darf nicht leer sein." },
            { kDlgOverwrite,          "Preset ueberschreiben?" },
            { kDlgOverwriteDesc,      "Ein Preset mit diesem Namen existiert bereits.\nUeberschreiben?" },
            { kDlgOverwriteBtn,       "Ueberschreiben" },
            { kDlgPresetSaved,        "Preset gespeichert" },
            { kDlgPresetSavedDesc,    "Benutzerdefiniertes Preset gespeichert:\n" },
            { kDlgSaveFailed,         "Speichern fehlgeschlagen" },
            { kDlgSaveFailedDesc,     "Preset-Datei konnte nicht geschrieben werden." },
            { kDlgDeletePreset,       "Preset loeschen?" },
            { kDlgDeletePresetDesc,   "Dieses benutzerdefinierte Preset dauerhaft loeschen?\n" },
            { kDlgDelete,             "Loeschen" },
            { kDlgDeleteFailed,       "Loeschen fehlgeschlagen" },
            { kDlgDeleteFailedDesc,   "Preset-Datei konnte nicht geloescht werden. Berechtigungen pruefen." },
            { kDlgPresetDeleted,      "Preset geloescht" },
            { kDlgPresetDeletedDesc,  "Benutzerdefiniertes Preset geloescht:\n" },
            { kDlgMidiLearn,          "MIDI-Lernen" },
            { kDlgMidiLearnDesc,      "MIDI-Controller bewegen, um diesen Parameter zuzuweisen.\nEscape zum Abbrechen." },
            { kDlgOk,                 "OK" },
            { kDlgDelete_,            "Loeschen" },
            { kMidiLearnSpeed,        "Geschwindigkeit" },
            { kMidiLearnAmount,       "Intensitaet" },
            { kMidiLearnFormant,      "Formant" },
            { kMidiLearnLeadRoom,      "Lead-Raum" },
            { kMidiLearnLeadHall,      "Lead-Hall" },
            { kMidiLearnHarmonyRoom,   "Harmonie-Raum" },
            { kMidiLearnHarmonyHall,   "Harmonie-Hall" },
            { kMidiLearnReverbDucking, "Reverb-Ducking" },
            { kMidiLearnOutputTrim,   "Output-Trim" },
            { kMidiLearnFlexTune,     "FlexTune" },
            { kMidiLearnHumanize,     "Humanisieren" },
            { kMidiLearnVibrato,       "Vibrato" },
            { kMidiLearnAttack,         "Attacke" },
            { kMidiLearnAttackRelease,  "Attacke Rel" },
            { kMidiLearnHarmonyGain,  "Harmonie-Lautstaerke" },
            { kMidiLearnHarmonyBlend, "Harmonie-Mischung" },
            { kMidiLearnHarmonyTone,  "Harmonie-Klangfarbe" },
            { kMidiLearnDelayMix,     "Delay-Mix" },
            { kFrameTitleCorrection,   "Korrektur" },
            { kFrameTitleKeyScale,     "Tonart & Tonleiter" },
            { kFrameTitleEffects,      "Effekte" },
            { kFrameTitleReverb,       "Hall" },
            { kFrameTitleHarmony,      "Harmonie" },
            { kHintScrollZoom,        "Rad: Scrollen | " },
            { kHintZoom,              "+Rad: Zoom" },
            { kHintAddPoint,          "Doppelklick: Punkt hinzufuegen | Rechtsklick: Kurven-Presets" },
            { kHintLiveMode,          "Live-Modus: Zum Kurveneditor wechseln zum Bearbeiten" },
        };

        static const std::unordered_map<std::string, const char*> spanish = {
            { kMenuTheme,          "Tema" },
            { kMenuDarkTheme,      "Tema oscuro" },
            { kMenuLightTheme,     "Tema claro" },
            { kMenuCleanCurves,    "Limpiar curvas" },
            { kMenuResetPlayhead,  "Reiniciar el cabezal" },
            { kMenuLanguage,       "Idioma" },
            { kMenuLatency,        "Latencia" },
            { kMenuMidiOut,        "Salida MIDI" },
            { kMenuMidiTarget,     "Tuning sigue entrada MIDI" },
            { kMenuTuningType,     "Tipo de afinacion" },
            { kMenuModern,         "Moderno" },
            { kMenuTransparent,    "Transparente" },
            {kMenuPitchDetection, "Deteccion de tono" },
            { kMenuFormantMode,    "Modo Formant" },
            { kMenuFormantLegacy,  "Legacy" },
            { kMenuFormantMulti,   "MultiFormant" },
            { kMenuCheckUpdates,   "Buscar actualizaciones" },
            { kMenuResetDefault,   "Restablecer valores predeterminados" },
            { kMenuBypass,         "Bypass" },
            { kMenuExportImage,    "Exportar como imagen..." },
            { kMenuInterface,     "Interfaz" },
            { kMenuAdvanced,      "Avanzado" },
            { kMenuAudioMidiSetup, "Ajustes de audio/MIDI" },
            { kMenuLowLatency,     "Baja latencia" },
            { kMenuQuality,        "Calidad" },
            { kMenuSafe,           "Seguro" },
            { kMenuDirectMonitoring, "Monitorizacion directa" },
            { kMenuLatencyFast,    "Rapido" },
            { kMenuLatencyStandard, "Estandar" },
            { kMenuLatencyHigh,    "Alta calidad" },
            { kMenuYinActive,      "YIN (activo)" },
            { kMenuShowWaveform,   "Mostrar forma de onda" },
            { kMenuWaveformDisplay, "Visualizacion de forma de onda" },
            { kMenuWaveformLine,   "Linea" },
            { kMenuWaveformMirror, "Espejo" },
            { kMenuWaveformSpectral, "Espectral" },
            { kMenuMidiLearn,      "Aprendizaje MIDI" },
            { kMenuChordDetection, "Detecci\u00f3n de acordes" },
            { kMenuKeyboardShortcuts, "Keyboard Shortcuts" },
            { kMenuConfirmReset,   "Confirmar reinicio" },
            { kMenuGuidedTour, "Visita guiada" },
            { kTourBack, "Atrás" },
            { kTourNext, "Siguiente" },
            { kTourFinish, "Terminar" },
            { kTourSkip, "Omitir" },
            { kTourStep1Title, "Escucha en vivo o edición de curvas" },
            { kTourStep1Body, "Use este interruptor para cambiar entre el modo Live, donde canta y escucha la corrección, y el Curve Editor, donde dibuja la corrección usted mismo." },
            { kTourStep2Title, "Tonalidad y escala" },
            { kTourStep2Body, "Elija aquí la tonalidad y la escala de su canción. Con la detección activada, OpenVoxTuner las encuentra a partir de su canto o del sidechain." },
            { kTourStep3Title, "Speed y Amount" },
            { kTourStep3Body, "Estas dos perillas son el corazón de la corrección: Speed ajusta la rapidez con la que la altura se lleva a la escala, Amount su intensidad. El interruptor junto a ellas elige el carácter de la corrección." },
            { kTourStep4Title, "Armonías" },
            { kTourStep4Body, "Active las armonías y elija cómo siguen las voces armónicas a su canto, desde una sola tercera hasta acordes completos con hasta 22 combinaciones." },
            { kTourStep5Title, "Curve Editor e importaciones" },
            { kTourStep5Body, "Aquí puede dibujar la corrección a mano y ajustar la curva detectada nota a nota. También puede soltar un archivo MIDI o de audio en cualquier parte del editor para convertir sus notas cantadas en una curva." },
            { kMenuCancel,         "Cancelar" },
            { kMenuDebugWindow,    "Ventana de debug" },
            { kMenuMorphSetSource, "Establecer origen (actual)" },
            { kMenuMorphSetTargetA, "Establecer destino desde ranura A" },
            { kMenuMorphSetTargetB, "Establecer destino desde ranura B" },
            { kMenuMorphAtoB,      "Morph A -> B" },
            { kMenuMorphUndo,      "Deshacer morph" },
            { kMenuMorphReset,     "Reiniciar morph" },
            { kMenuSavePresetAs,   "Guardar preset como..." },
            { kMenuDeletePreset,   "Eliminar..." },
            { kMenuFactory,        "Fabrica" },
            { kMenuCustom,         "Personalizado" },
            { kMenuSavePluginPresetAs, "Guardar preset de plugin como..." },
            { kMenuDeletePluginPreset, "Eliminar..." },
            { kMenuCurvePresets,   "Presets de curva" },
            { kMenuAutoScroll,     "Auto-Scroll" },
            { kMenuPresetGallery,  "Galeria de presets" },
            { kMenuShowInputTrace, "Mostrar traza de entrada" },
            { kMenuShowHarmoniesTrace, "Mostrar traza de armon\u00edas" },
            { kMenuLoopPlayhead,   "Bucle playhead (Compases)" },
            { kMenuImportMidi,    "Importar MIDI..." },
            { kMenuTooltipDelay,   "Retraso del tooltip" },
            { kLabelTooltipDelaySlow,   "Lento" },
            { kLabelTooltipDelayNormal, "Normal" },
            { kLabelTooltipDelayFast,   "Rapido" },
            { kMenuTempo,          "Tempo" },
            { kMidiDialogTitle,    "Importar MIDI" },
            { kMidiErrorCannotOpen, "No se puede abrir el archivo MIDI." },
            { kMidiErrorInvalid,   "Formato de archivo MIDI no valido." },
            { kMidiErrorTooFew,    "El archivo MIDI contiene menos de 2 notas." },
            { kMidiErrorWrongTab,  "Por favor, cambie primero a la pestana Editor de curvas." },
            { kMidiStrategy,       "Estrategia:" },
            { kMidiChannel,        "Canal:" },
            { kMidiStrategyHighest, "Nota mas aguda (melodia principal)" },
            { kMidiStrategyLowest,  "Nota mas grave (linea de bajo)" },
            { kMidiStrategyLoudest, "Nota mas fuerte (por velocidad)" },
            { kMidiStrategyChannel, "Canal MIDI especifico" },
            { kMidiBtnImport,      "Importar" },
            { kMenuImportAudio,    "Importar audio..." },
            { kAudioDialogTitle,   "Importar audio" },
            { kAudioErrorWrongTab, "Por favor, cambie primero a la pestana Editor de curvas antes de importar archivos de audio." },
            { kAudioErrorNoNotes,  "No se detecto ninguna nota cantada en este archivo de audio." },
            { kAudioErrorTooFew,   "El archivo de audio contiene menos de 2 notas detectadas." },
            { kAudioDuration,      "Duracion:" },
            { kAudioSampleRate,    "Frecuencia de muestreo:" },
            { kAudioChannels,      "Canales:" },
            { kAudioNotesDetected, "Notas detectadas:" },
            { kAudioSnapToScale,   "Ajustar a la escala" },
            { kAudioFormatsHint,   "Formatos compatibles: WAV, AIFF, FLAC, OGG (MP3 no compatible)." },
            { kAudioBtnImport,     "Importar" },
            { kTooltipCurveOptions, "Opciones del editor de curva" },
            { kTooltipPlay,        "Reproducir (iniciar la linea de tiempo standalone)" },
            { kTooltipStop,        "Detener (congelar la linea de tiempo standalone para editar)" },
            { kTooltipRewind,      "Volver al inicio (reiniciar el playhead)" },
            { kTabLive,            "En vivo" },
            { kTabCurveEditor,     "Editor de curva" },
            { kLabelSpeed,         "Velocidad (ms)" },
            { kLabelAmount,        "Intensidad" },
            { kLabelScale,         "Escala" },
            { kLabelRoot,          "Tono base" },
            { kLabelKeySource,     "Fuente" },
            { kLabelCompanionGroup, "Grupo" },
            { kLabelKeyDetect,      "Deteccion de tonalidad" },
            { kLabelVolume,        "Volumen" },
            { kLabelBlend,         "Mezcla" },
            { kTooltipSpeed,        "Velocidad de correccion en milisegundos. Mas bajo = seguimiento de tono mas rapido." },
            { kTooltipAmount,       "Cantidad de correccion (0 % = natural, 100 % = totalmente corregido al objetivo)." },
            { kTooltipAdvanced,      "Mostrar / ocultar los controles avanzados de correccion (Humanize, Vibrato)." },
            { kTooltipVolume,       "Volumen de salida de las voces de armonia." },
            { kTooltipBlend,        "Equilibrio entre la voz principal y las voces de armonia generadas." },
            { kLabelFlex,          "Flex" },
            { kLabelHumanize,      "Humanizar" },
            { kLabelVibrato,       "Vibrato" },
            { kLabelAttackBtn,     "Ataque" },
            { kLabelAttackRelease, "Rel" },
            { kLabelFormant,       "Formante" },
            { kLabelReverb,        "Reverb" },
            { kLabelMix,           "Mix" },
            { kLabelHarmony,       "Armonia" },
            { kLabelFormantMode,   "Modo Formante" },
            { kLabelFormantLegacy,  "Clasico" },
            { kLabelFormantMulti,   "Multi-Formante" },
            { kLabelCorrectionMode, "Modo de correccion" },
            { kLabelModern,         "Moderno" },
            { kLabelTransparent,    "Transparente" },
            { kLabelBypass,         "Bypass" },
            { kLabelMidiOut,        "Salida MIDI" },
            { kLabelUseVoice,       "Usar voz" },
            { kLabelSnap,           "Ajustar a escala" },
            { kLabelSnapGrid,       "Ajustar a cuadricula" },
            { kLabelStepMode,       "Modo escalera" },
            { kLabelClear,          "Borrar" },
            { kLabelPresets,        "Presets" },
            { kLabelHelp,           "Ayuda" },
            { kLabelUpdates,        "Actualizaciones" },
            { kUseVoice,            "Usar voz" },
            { kLabelHarmonyBtn,     "Armonia" },
            { kLabelHarmonyFollow,  "Seguir lead" },
            { kLabelHarmonyGainMatch, "Gain Match" },
            { kLabelFormantBtn,     "Formante" },
            { kLabelNoiseGate,   "Puerta" },
            { kTooltipNoiseGate, "Activar/desactivar la puerta de ruido en la entrada de audio." },
            { kLabelUpwardComp,     "Compress" },
            { kTooltipUpwardCompEn,  "Activar/desactivar el compresor ascendente: eleva los pasajes suaves de la voz para que la correccion se mantenga pareja." },
            { kTooltipEffectsMore, "Mostrar Formant y De-Esser" },
            { kTooltipHarmonyMore, "Mostrar / ocultar los botones de Harmony (Volume, Blend, Formant, Attack)" },
            { kTooltipReverbMore, "Mostrar / ocultar la columna Armonía y la cantidad Ducking; la columna Lead sigue visible." },
            { kTooltipUpwardCompAmount, "Cantidad de compression ascendente en los pasajes suaves." },
            { kLabelThreshold,   "Umbral" },
            { kTooltipThreshold, "Umbral de la puerta de ruido en dB. Las senales por debajo se silencian." },
            { kLabelReverbBtn,      "Lead" },          // jargon kept in Spanish: the room carries the lead voice
            { kLabelPadReverbBtn,   "Armonías" },
            { kLabelRoom,           "Sala" },
            { kLabelHall,           "Hall" },

            { kLabelDuckBtn,        "Ducking" },
            { kLabelLimiterBtn,     "Limitador" },
            { kLabelDouble,         "Doblador" },
            { kLabelTone,           "Tono" },
            { kLabelModernBtn,      "Moderno" },
            { kLabelTransparentBtn, "Transparente" },
            { kLabelHardTune,       "Hard" },
            { kLabelMidiTargetBtn,  "OBJ. MIDI" },
            { kLabelMidiFollowBadge, "SIGUE ENTRADA MIDI" },
            { kLabelDebug,          "Debug" },
            { kLabelAutoScroll,     "Auto-Scroll" },
            { kLabelMeasures,       "Compases" },
            { kLabelMorph,          "Morph" },
            { kLabelCpu,            "CPU " },
            { kLabelMeterGr,        "GR" },
            { kLabelMeterTrim,      "TRIM" },
            { kScaleChromatic,        "Cromatica" },
            { kScaleMajor,            "Mayor" },
            { kScaleMelodicMinor,     "Menor melodica" },
            { kScaleHarmonicMinor,    "Menor armonica" },
            { kScaleNaturalMinor,     "Menor natural" },
            { kScaleMajorPentatonic,  "Pentatonica mayor" },
            { kScaleMinorPentatonic,  "Pentatonica menor" },
            { kScaleBlues,            "Blues" },
            { kScaleDorian,           "Dorico" },
            { kScalePhrygian,         "Frigio" },
            { kScaleLydian,           "Lidio" },
            { kScaleMixolydian,       "Mixolidio" },
            { kScaleLocrian,          "Locrio" },
            { kScaleCustom,           "Personalizada" },
            { kHarmonyNone,            "Ninguno" },
            { kHarmony3rdBelow,        "3a abajo" },
            { kHarmony3rdAbove,        "3a arriba" },
            { kHarmony3rdBelowAbove,   "3a abajo + arriba" },
            { kHarmony4thBelow,        "4a abajo" },
            { kHarmony4thAbove,        "4a arriba" },
            { kHarmony4thBelowAbove,   "4a abajo + arriba" },
            { kHarmony5thBelow,        "5a abajo" },
            { kHarmony5thAbove,        "5a arriba" },
            { kHarmony5thBelowAbove,   "5a abajo + arriba" },
            { kHarmony3rdBelow5thAbove, "3a abajo + 5a arriba" },
            { kHarmony5thBelow3rdAbove, "5a abajo + 3a arriba" },
            { kHarmonyOctaveBelow,     "Octava abajo" },
            { kHarmonyOctaveAbove,     "Octava arriba" },
            { kHarmonyOctaveBelowAbove, "Octava abajo + arriba" },
            { kHarmonyVocalStack3,     "Pila vocal (3 voces)" },
            { kHarmonyVocalStack4,     "Pila vocal (4 voces)" },
            { kHarmonyPowerChord,      "Power Chord" },
            { kHarmonyParallel3rd,     "Tercia paralela" },
            { kHarmonyDrone,           "Drone" },
            { kHarmonyUnison2,         "Unisono (2 voces)" },
            { kHarmonyUnisonOctaves4,  "Unisono + Octavas (4 voces)" },
            { kVoiceTypeUniversal,    "Universal" },
            { kVoiceTypeBass,         "Bajo (E2-E4)" },
            { kVoiceTypeBaritone,     "Baritono (A2-A4)" },
            { kVoiceTypeTenor,        "Tenor (C3-C5)" },
            { kVoiceTypeAlto,         "Alto (F3-F5)" },
            { kVoiceTypeSoprano,      "Soprano (C4-C6)" },
            { kVoiceTypeLabel,        "Tipo de voz" },
            { kVoiceTypeRangeFormat,  "%s (%s-%s)" },
            { kTooltipVoiceType,       "Restringe la deteccion de tono a un tipo de voz. Universal (por defecto) sirve para cualquier voz. Bajo / Baritono / Tenor / Alto / Soprano hacen la deteccion mas precisa en ese registro. El dessersor tambien trabaja mas alto o mas bajo segun la voz." },
            { kLabelVoiceTypeMode,      "Modo de voz" },
            { kTooltipVoiceTypeMode,    "Quien decide el registro de voz.\n  Off      - Usted lo ajusta a mano, no se mide nada.\n  Suggest  - Se mide la extension cantada y se muestra el registro que encaja; usted lo acepta a mano.\n  Auto     - El registro medido se aplica cuando se mantiene estable, y se vuelve a ampliar cuando la voz sale de su rango. Mientras Auto esta activo, decide la medicion." },
            { kVoiceTypeModeOff,        "Off" },
            { kVoiceTypeModeSuggest,    "Sugerencia" },
            { kVoiceTypeModeAuto,       "Auto" },
            { kVoiceTypeDetectedFormat, "Detectado: %s" },
            { kLabelFormantStrategy,  "Estrategia Formante" },
            { kTooltipFormantStrategy,  "Cuanto modifica la correccion el timbre de la voz.\n  Subtle   - Apenas toca el timbre, el mas natural.\n  Balanced - Mantiene un timbre claro y natural.\n  Marked   - Modifica mas el timbre, la correccion se oye mas.\n  Reactive - Sigue el vibrato y los pequenos cambios de tono mas rapido.\n  Precise  - Solo desplaza el timbre, sin colorarlo." },
            { kFormantStrategySubtle,   "Sutil" },
            { kFormantStrategyBalanced, "Equilibrado" },
            { kFormantStrategyMarked,   "Marcado" },
            { kFormantStrategyReactive, "Reactivo" },
            { kFormantStrategyPrecise,  "Preciso" },
            { kTooltipZoomIn,      "Acercar (rango estrecho)" },
            { kTooltipZoomOut,     "Alejar (rango amplio)" },
            { kTooltipScrollUp,    "Desplazar arriba (agudos)" },
            { kTooltipScrollDown,  "Desplazar abajo (graves)" },
            { kTooltipResetView,   "Restablecer zoom y desplazamiento" },
            { kTooltipSnapToScale,    "Ajustar puntos a la escala" },
            { kTooltipSnapToGrid,     "Ajustar puntos a la cuadricula" },
            { kTooltipStepMode,       "Interpolacion escalonada" },
            { kTooltipClearAll,       "Borrar todos los puntos" },
            { kTooltipPresets,        "Gestionar presets" },
            { kTooltipMidiOut,        "Activar salida MIDI" },
            { kTooltipMidiTarget,    "Activar objetivo MIDI (seguimiento): una nota MIDI mantenida conduce el objetivo de correccion (la voz se ajusta a la nota)." },
            { kTooltipMidiTargetIcon, "Activar objetivo MIDI (seguimiento)" },
            { kTooltipCorrection,     "Moderno = correccion agresiva. Transparente = mas suave, preserva transiciones. Hard = el ajuste mas crudo (sin suavizado ni preservacion de formantes), para el efecto hard tune." },
            { kTooltipHarmonyEn,      "Activar/desactivar generacion de armonia." },
            { kTooltipHarmonyFollow,   "Cuando esta activo (por defecto), las voces de armonia siguen a la voz principal: conservan su vibrato y su tempo y se mueven con ella en lugar de quedar fijas a la escala. Cuando esta inactivo, cada nota de armonia se queda en la escala." },
            { kTooltipHarmonyGainMatch,  "Cuando esta activo (por defecto), las voces de armonia se bajan para que el volumen total sea el de la voz sola, sea cual sea el numero de voces de armonia. La voz principal no se toca." },
            { kTooltipHarmonyAttack,  "Ataque de armonia: duracion de fundido de entrada por voz. Ataques de armonia mas suaves y progresivos. Cuando la Noise Gate esta activa, el ataque sigue el gate." },
            { kTooltipHarmonyFormant, "Desplazamiento de formante para voces de armonia (semitonos)" },
            { kTooltipDoubleAmount,  "Duplicador estereo de la voz principal: una segunda copia, ligeramente desafinada y ligeramente retardada, colocada al otro lado. Funciona incluso sin armonia." },
            { kTooltipDoubleEn,       "Activar/desactivar el doblador estereo. El valor se conserva al apagarlo." },
            { kLabelDeesser,          "Dessersor" },
            { kTooltipDeesserEnable,  "Suaviza las sibilantes (s, sh, t) de la voz principal corregida. Al apagarlo, la voz queda intacta." },
            { kTooltipDeesserAmount,  "Intensidad del dessersor: fija a la vez el nivel de activacion y la profundidad. 0% no cambia nada, 100% es lo mas profundo." },
            // Saturation: drive suave en la salida master. El nombre sigue siendo drive / calidez, nunca «cinta».
            { kLabelSaturation,          "Saturación" },
            { kTooltipSaturationEnable,   "Anade un drive suave a la voz: mas mordiente y presencia. Al apagarlo, la senal queda intacta." },
            { kTooltipSaturationDrive,   "Intensidad del limitador suave: 0% es transparente, 100% es lo más duro. El nivel se mantiene automáticamente al subirlo." },
            { kTooltipSaturationWarmth,  "Calidez de los armónicos que crea el drive: 0% los deja brillantes, 100% los redondea." },
            { kTooltipDelayFeedback,     "Cuanto de cada eco vuelve al delay: 0 % da una sola repeticion, 100 % deja que los ecos se acumulen." },
            { kTooltipDelayDivision,     "Longitud del eco, como valor de nota sincronizado con el tempo del host, de la mas corta a la mas larga: 1/8T, 1/8, 1/4T, 1/8D, 1/4, 1/2T, 1/4D, 1/2 y 1/2D de pulso (D = con puntillo, T = tresillo). Cuanto mas corto el valor, mas juntas las repeticiones." },
            { kTooltipDelayMix,          "Cuanto eco se mezcla: 0 % deja la voz seca, 100 % es solo el eco." },
            { kTooltipDelayEn,           "Activar/desactivar el delay: un eco sincronizado con el tempo sobre la voz, con las repeticiones alternando a izquierda y derecha." },
            { kLabelSaturationDrive,     "Drive" },
            { kLabelSaturationWarmth,    "Calidez" },
            // Retardo: eco sincronizado al tempo en el bus del lead, en la barra de efectos.
            { kLabelDelay,               "Retardo" },
            { kLabelDelayDivision,       "División" },
            { kLabelDelayMix,            "Mezcla" },
            { kLabelDelayFeedback,       "Feedback" },          // audio jargon, like Lead / Ducking / Gate: the full word needs 44 px where a half-column cell gives 36
            { kTooltipLeadReverbEn,    "Reverb del lead: on/off. En On se aplican de inmediato las dos cantidades ya puestas en los mandos de abajo (Sala y Hall): vienen ajustadas para cantar, así que puedes empezar a cantar ya. En Off no se envía nada: la voz queda totalmente seca." },
            { kTooltipHarmonyReverbEn, "Reverb de las armonías: on/off. Las voces de armonía tienen sus propias cantidades de Sala y Hall, separadas de las del lead: el coro puede sonar en un espacio más amplio que la voz principal." },
            { kTooltipLeadRoom,        "Cuánto lead va a la sala corta (unos 1,2 s de cola). Añade un espacio cercano y natural; la voz seca se queda a nivel completo, así que subirlo nunca baja la voz." },
            { kTooltipLeadHall,         "Cuanto lead va al hall largo (unos 2,4 s). La voz conserva su nivel y el hall solo anade una cola detras." },
            { kTooltipHarmonyRoom,     "Cuánto de las armonías va a la sala corta. Un poco mantiene el coro en el mismo espacio cercano que el lead." },
            { kTooltipHarmonyHall,     "Cuánto de las armonías va al hall largo. El coro lo aguanta bien: gana tamaño por debajo del lead en vez de competir con él." },
            { kTooltipReverbDucking,   "Cuánto se retira la reverb mientras cantas: a 0 no se mueve, a 100 % baja hasta 12 dB cuando la voz es fuerte. Las palabras quedan claras sin que una puerta corte la cola. Sigue al lead corregido, no al noise gate." },
            { kTooltipLimiterEn,       "Limitador de picos en la salida: retiene los picos en lugar de dejarlos recortar. No anade retardo a la senal." },
            { kTooltipOutputTrim,     "Trim de salida en dB: la ganancia aplicada antes del limitador. Ajusta el nivel del plugin en la mezcla sin tocar el equilibrio de las armonías." },
            { kTooltipOutputMeter,    "Barra: el nivel que sale del plugin. Rojo: cuánto lo baja el limitador. Trim: tu trim de salida." },
            { kTooltipFormant,        "Activar/desactivar desplazamiento de formante." },
            { kTooltipFlexTune,       "Deadband en cents: las entradas en este rango no se corrigen." },
            { kTooltipHumanize,       "Fluctuaciones aleatorias de tono en cents al aplicar correccion." },
            { kTooltipVibrato,        "Preservacion de vibrato (0-100 %): corrige respecto al tono central suavizado para que la modulacion del vibrato sobreviva mientras la nota se ajusta a la escala." },
            { kTooltipAttack,           "Suaviza la correccion en los ataques de nota, para conservar el ataque natural de cada nota." },
            { kTooltipAttackRelease,   "Release de ataque (ms): cuanto tarda la correccion en volver al maximo tras un ataque." },
            { kTooltipKeySource,         "De donde viene la tonalidad cuando la deteccion esta activa: Auto (se analiza la entrada), OpenVoxKey (la tonalidad enviada por la app acompanante OpenVoxKey) o Sidechain (se analiza la entrada de sidechain)." },
            { kTooltipKeyDetect,          "Deteccion de tonalidad/gamme: cuando esta activa, la tonalidad y la gamme se detectan automaticamente. Fuente: Auto (se analiza la entrada), OpenVoxKey (la tonalidad enviada por la app acompanante OpenVoxKey) o Sidechain (se analiza la entrada de sidechain). Cuando esta inactiva, eliges la tonalidad y la gamme." },
            { kTooltipCompanionGroup,   "Letra de grupo del companion. Debe coincidir con la instancia OpenVoxKey de la que quieres recibir la tonalidad (A-D)." },
            { kTooltipToneColor,      "Color de tono para armonias sintetizadas." },
            { kTooltipAB,             "A/B: Clic para alternar entre ranura A y B. Clic derecho para guardar." },
            { kTooltipReset,          "Reiniciar posicion de reproduccion." },
            { kTooltipCheckUpdates,   "Verificar la ultima version de OpenVoxTuner en GitHub." },
            { kTooltipMorphDrag,      "Arrastrar para morph entre ranura A (izquierda) y ranura B (derecha).\nDoble clic para ajustar al 50%.\nClic derecho para opciones." },
            { kTooltipMorphLabel,     "Morph entre dos estados del plugin. Hacer clic en A o B para configurar las ranuras, luego arrastrar el deslizador." },
            { kTooltipResetTransportDetail, "Reiniciar posicion de reproduccion.\nReinicia el offset de la linea de tiempo (util en Standalone / VST3 clasico)." },
            { kTooltipBypassIcon,     "Omitir procesamiento de audio.\nCuando esta activado, el audio pasa sin correccion." },
            { kTooltipMidiOutIcon,    "Activar salida MIDI" },
            { kTooltipMenuOptions,    "Opciones de OpenVoxTuner" },
            { kTooltipDebugWindow,    "Abrir ventana de debug: registro MIDI, prueba ataque/liberacion" },
            { kTooltipUpdateAvailable, "Abrir la ultima version de OpenVoxTuner." },
            { kTooltipUpdateReleases, "Abrir la pagina de versiones de OpenVoxTuner." },
            { kTooltipAbSlotA,        "Clic: cargar ranura A. Clic derecho: guardar estado actual." },
            { kTooltipAbSlotB,        "Clic: cargar ranura B. Clic derecho: guardar estado actual." },
            { kTooltipAutoScroll,     "Desplazar automaticamente la vista del editor durante la reproduccion" },
            { kTooltipPresetGallery,  "Abrir la galeria de presets" },
            { kTooltipUndo,           "Deshacer (Ctrl+Z)" },
            { kTooltipRedo,           "Rehacer (Ctrl+Y)" },
            { kLabelUndo,             "Deshacer" },
            { kLabelRedo,             "Rehacer" },
            { kTooltipPluginPreset,      "Preset de plugin" },
            { kTooltipPluginPresetPrev,  "Preset anterior" },
            { kTooltipPluginPresetNext,  "Preset siguiente" },
            { kTooltipPluginPresetSave,  "Guardar preset de plugin" },
            { kButtonPianoRoll,       "Piano Roll" },
            { kTooltipPianoRoll,      "Activa la edicion tipo piano-roll (notas ajustadas a las filas del teclado)" },
            { kLegendInput,           "Entrada" },
            { kLegendOutput,          "Salida" },
            { kLegendHarmony,         "Harm." },
            { kLegendScrollHint,      "Rueda: Desplazar" },
            { kLegendZoomHint,        "Ctrl+Rueda: Zoom" },
            { kLegendInTune,          "afinado" },
            { kStatusChecking,        "Verificando..." },
            { kStatusUpdateAvailable, "Actualizacion disponible" },
            { kStatusUpToDate,        "Actualizado" },
            { kStatusUpdateFailed,    "Error en la verificacion" },
            { kStatusUpdatePrefix,    "Actualizar " },
            { kHelpTitle,             "Atajos de teclado y controles de raton" },
            { kHelpCloseHint,         "Hacer clic en cualquier lugar para cerrar" },
            { kHelpMouseWheel,        "Desplazar verticalmente (tono)" },
            { kHelpCtrlWheel,         "Acercar/alejar" },
            { kHelpClickDrag,         "Mover puntos de curva" },
            { kHelpDoubleClick,       "Agregar nuevo punto de curva" },
            { kHelpRightClick,        "Eliminar punto de curva" },
            { kHelpCopy,              "Copiar puntos seleccionados" },
            { kHelpPaste,             "Pegar puntos copiados" },
            { kHelpDelete,            "Eliminar puntos seleccionados" },
            { kHelpUndo,              "Deshacer" },
            { kHelpRedo,              "Rehacer" },
            { kHelpToggleHelp,        "Mostrar/ocultar esta ayuda" },
            { kHelpScope,             "Los atajos se aplican en el editor de curva con el foco" },
            { kDlgExport,             "Exportar" },
            { kDlgExportPng,          "Exportar la vista actual como PNG" },
            { kDlgExportNotFound,     "No se pudo encontrar el componente que exportar." },
            { kDlgImageSaved,         "Imagen guardada en:\n" },
            { kDlgImageFailed,        "Error al guardar la imagen." },
            { kDlgSavePreset,         "Guardar preset" },
            { kDlgSavePresetDesc,     "Guardar la configuracion actual del editor de curva como un preset personalizado." },
            { kDlgSavePluginPreset,    "Guardar preset de plugin" },
            { kDlgSavePluginPresetDesc, "Guardar la configuracion actual del plugin como un preset personalizado." },
            { kDlgSave,               "Guardar" },
            { kDlgInvalidName,        "Nombre invalido" },
            { kDlgEmptyName,          "El nombre del preset no puede estar vacio." },
            { kDlgOverwrite,          "Sobrescribir preset?" },
            { kDlgOverwriteDesc,      "Ya existe un preset con este nombre.\nSobrescribirlo?" },
            { kDlgOverwriteBtn,       "Sobrescribir" },
            { kDlgPresetSaved,        "Preset guardado" },
            { kDlgPresetSavedDesc,    "Preset personalizado guardado:\n" },
            { kDlgSaveFailed,         "Error al guardar" },
            { kDlgSaveFailedDesc,     "No se pudo escribir el archivo de preset." },
            { kDlgDeletePreset,       "Eliminar preset?" },
            { kDlgDeletePresetDesc,   "Eliminar este preset personalizado permanentemente?\n" },
            { kDlgDelete,             "Eliminar" },
            { kDlgDeleteFailed,       "Error al eliminar" },
            { kDlgDeleteFailedDesc,   "No se pudo eliminar el archivo de preset. Verifique los permisos." },
            { kDlgPresetDeleted,      "Preset eliminado" },
            { kDlgPresetDeletedDesc,  "Preset personalizado eliminado:\n" },
            { kDlgMidiLearn,          "Aprendizaje MIDI" },
            { kDlgMidiLearnDesc,      "Mover un controlador MIDI para asignarlo a este parametro.\nPresionar Escape para cancelar." },
            { kDlgOk,                 "OK" },
            { kDlgDelete_,            "Eliminar" },
            { kMidiLearnSpeed,        "Velocidad" },
            { kMidiLearnAmount,       "Intensidad" },
            { kMidiLearnFormant,      "Formante" },
            { kMidiLearnLeadRoom,      "Sala lead" },
            { kMidiLearnLeadHall,      "Hall lead" },
            { kMidiLearnHarmonyRoom,   "Sala armonías" },
            { kMidiLearnHarmonyHall,   "Hall armonías" },
            { kMidiLearnReverbDucking, "Ducking reverb" },
            { kMidiLearnOutputTrim,   "Trim de salida" },
            { kMidiLearnFlexTune,     "FlexTune" },
            { kMidiLearnHumanize,     "Humanizar" },
            { kMidiLearnVibrato,       "Vibrato" },
            { kMidiLearnAttack,         "Ataque" },
            { kMidiLearnAttackRelease,  "Rel ataque" },
            { kMidiLearnHarmonyGain,  "Ganancia de armonia" },
            { kMidiLearnHarmonyBlend, "Mezcla de armonia" },
            { kMidiLearnHarmonyTone,  "Tono de armonia" },
            { kMidiLearnDelayMix,     "Mix delay" },
            { kFrameTitleCorrection,   "Corrección" },
            { kFrameTitleKeyScale,     "Tono y escala" },
            { kFrameTitleEffects,      "Efectos" },
            { kFrameTitleReverb,       "Reverb" },
            { kFrameTitleHarmony,      "Armonía" },
            { kHintScrollZoom,        "Rueda: Desplazar | " },
            { kHintZoom,              "+Rueda: Zoom" },
            { kHintAddPoint,          "Doble clic: Agregar punto | Clic derecho: Presets de curva" },
            { kHintLiveMode,          "Modo En vivo: cambiar al Editor de curva para editar" },
        };

        static const std::unordered_map<std::string, const char*> japanese = {
            { kMenuTheme,          "テーマ" },
            { kMenuDarkTheme,      "ダークテーマ" },
            { kMenuLightTheme,     "ライトテーマ" },
            { kMenuCleanCurves,    "カーブをクリア" },
            { kMenuResetPlayhead,  "再生位置をリセット" },
            { kMenuLanguage,       "言語" },
            { kMenuLatency,        "レイテンシ" },
            { kMenuMidiOut,        "MIDI出力" },
            { kMenuMidiTarget,     "MIDI\u5165\u529b\u306b\u8ffd\u5f93" },
            { kMenuTuningType,     "チューニングタイプ" },
            { kMenuModern,         "モダン" },
            { kMenuTransparent,    "トランズペアレント" },
            {kMenuPitchDetection, "ピッチ検出" },
            { kMenuFormantMode,    "フォルマント モード" },
            { kMenuFormantLegacy,  "レガシー" },
            { kMenuFormantMulti,   "マルチフォルマント" },
            { kMenuCheckUpdates,   "アップデートを確認" },
            { kMenuResetDefault,   "デフォルトに戻す" },
            { kMenuBypass,         "バイパス" },
            { kMenuExportImage,    "画像としてエクスポート..." },
            { kMenuInterface,     "\u30a4\u30f3\u30bf\u30fc\u30d5\u30a7\u30fc\u30b9" },
            { kMenuAdvanced,      "\u8a73\u7d30\u8a2d\u5b9a" },
            { kMenuAudioMidiSetup, "\u30aa\u30c7\u30a3\u30aa/MIDI\u8a2d\u5b9a" },
            { kMenuLowLatency,     "低レイテンシ" },
            { kMenuQuality,        "クオリティ" },
            { kMenuSafe,           "セーフ" },
            { kMenuDirectMonitoring, "ダイレクトモニタリング" },
            { kMenuLatencyFast,    "高速" },
            { kMenuLatencyStandard, "標準" },
            { kMenuLatencyHigh,    "高音質" },
            { kMenuYinActive,      "YIN (アクティブ)" },
            { kMenuShowWaveform,   "波形を表示" },
            { kMenuWaveformDisplay, "波形表示" },
            { kMenuWaveformLine,   "ライン" },
            { kMenuWaveformMirror, "ミラー" },
            { kMenuWaveformSpectral, "スペクトル" },
            { kMenuMidiLearn,      "MIDI学習" },
            { kMenuChordDetection, "コード検出" },
            { kMenuKeyboardShortcuts, "Keyboard Shortcuts" },
            { kMenuConfirmReset,   "リセットを確認" },
            { kMenuGuidedTour, "ガイドツアー" },
            { kTourBack, "戻る" },
            { kTourNext, "次へ" },
            { kTourFinish, "完了" },
            { kTourSkip, "スキップ" },
            { kTourStep1Title, "ライブ試聴とカーブ編集" },
            { kTourStep1Body, "このスイッチで、歌って補正を聞くライブモードと、補正を自分で描くカーブエディタを切り替えます。" },
            { kTourStep2Title, "キーとスケール" },
            { kTourStep2Body, "ここで曲のキーとスケールを選びます。検出をオンにすると、歌声やサイドチェーンから自動で見つけます。" },
            { kTourStep3Title, "スピードとアマウント" },
            { kTourStep3Body, "この2つのノブが補正の要です。スピードは音高をスケールに寄せる速さ、アマウントはその強さを決めます。隣のスイッチで補正のキャラクターを選びます。" },
            { kTourStep4Title, "ハーモニー" },
            { kTourStep4Body, "ハーモニーをオンにして、歌にどう追従するか選べます。単独の3度から22種類のフルコードまであります。" },
            { kTourStep5Title, "カーブエディタとインポート" },
            { kTourStep5Body, "ここでは補正を手で描き、検出されたカーブをノートごとに調整できます。MIDIやオーディオファイルをエディタにドロップすると、歌われたノートがカーブになります。" },
            { kMenuCancel,         "キャンセル" },
            { kMenuDebugWindow,    "デバッグウィンドウ" },
            { kMenuMorphSetSource, "ソースを設定（現在）" },
            { kMenuMorphSetTargetA, "A/BスロットAからターゲットを設定" },
            { kMenuMorphSetTargetB, "A/BスロットBからターゲットを設定" },
            { kMenuMorphAtoB,      "モーフ A -> B" },
            { kMenuMorphUndo,      "モーフを元に戻す" },
            { kMenuMorphReset,     "モーフをリセット" },
            { kMenuSavePresetAs,   "プリセットを名前を付けて保存..." },
            { kMenuDeletePreset,   "削除..." },
            { kMenuFactory,        "ファクトリ" },
            { kMenuCustom,         "カスタム" },
            { kMenuSavePluginPresetAs, "プラグインプリセットを名前を付けて保存..." },
            { kMenuDeletePluginPreset, "削除..." },
            { kMenuCurvePresets,   "カーブプリセット" },
            { kMenuAutoScroll,     "自動スクロール" },
            { kMenuPresetGallery,  "プリセットギャラリー" },
            { kMenuShowInputTrace, "入力トレースを表示" },
            { kMenuShowHarmoniesTrace, "\u30cf\u30fc\u30e2\u30cb\u30fc\u30c8\u30ec\u30fc\u30b9\u3092\u8868\u793a" },
            { kMenuLoopPlayhead,   "ループ再生 (小節)" },
            { kMenuImportMidi,    "MIDIをインポート..." },
            { kMenuTooltipDelay,   "ツールチップ表示遅延" },
            { kLabelTooltipDelaySlow,   "遅い" },
            { kLabelTooltipDelayNormal, "普通" },
            { kLabelTooltipDelayFast,   "速い" },
            { kMenuTempo,          "テンポ" },
            { kMidiDialogTitle,    "MIDIインポート" },
            { kMidiErrorCannotOpen, "MIDIファイルを開けません。" },
            { kMidiErrorInvalid,   "無効なMIDIファイル形式です。" },
            { kMidiErrorTooFew,    "MIDIファイルに音符が2未満です。" },
            { kMidiErrorWrongTab,  "MIDIファイルをインポートする前に、カーブエディタタブに切り替えてください。" },
            { kMidiStrategy,       "戦略:" },
            { kMidiChannel,        "チャンネル:" },
            { kMidiStrategyHighest, "最も高い音（主旋律）" },
            { kMidiStrategyLowest,  "最も低い音（ベースライン）" },
            { kMidiStrategyLoudest, "最も強い音（ベロシティ）" },
            { kMidiStrategyChannel, "特定のMIDIチャンネル" },
            { kMidiBtnImport,      "インポート" },
            { kMenuImportAudio,    "オーディオをインポート..." },
            { kAudioDialogTitle,   "オーディオのインポート" },
            { kAudioErrorWrongTab, "オーディオファイルをインポートする前に、カーブエディタタブに切り替えてください。" },
            { kAudioErrorNoNotes,  "このオーディオファイルには歌声のピッチが検出されませんでした。" },
            { kAudioErrorTooFew,   "オーディオファイルの検出ノートが2未満です。" },
            { kAudioDuration,      "長さ:" },
            { kAudioSampleRate,    "サンプルレート:" },
            { kAudioChannels,      "チャンネル:" },
            { kAudioNotesDetected, "検出ノート数:" },
            { kAudioSnapToScale,   "スケールに吸着" },
            { kAudioFormatsHint,   "対応形式: WAV、AIFF、FLAC、OGG（MP3は非対応）。" },
            { kAudioBtnImport,     "インポート" },
            { kTooltipCurveOptions, "カーブエディタのオプション" },
            { kTooltipPlay,        "再生（スタンドアロンのタイムラインを開始）" },
            { kTooltipStop,        "停止（編集のためにスタンドアロンのタイムラインを停止）" },
            { kTooltipRewind,      "最初に戻る（再生位置をリセット）" },
            { kTabLive,            "ライブ" },
            { kTabCurveEditor,     "カーブエディタ" },
            { kLabelSpeed,         "スピード (ms)" },
            { kLabelAmount,        "量" },
            { kLabelScale,         "スケール" },
            { kLabelRoot,          "キー" },
            { kLabelKeySource,     "検出元" },
            { kLabelCompanionGroup, "グループ" },
            { kLabelKeyDetect,      "キー/スケール検出" },
            { kLabelVolume,        "音量" },
            { kLabelBlend,         "ブレンド" },
            { kTooltipSpeed,        "補正速度（ミリ秒）。低いほどピッチ追従が速くなります。" },
            { kTooltipAmount,       "補正量（0% = 自然、100% = 目標音程に完全補正）。" },
            { kTooltipAdvanced,      "高度な補正ノブ（Humanize、Vibrato）の表示 / 非表示を切り替えます。" },
            { kTooltipVolume,       "ハーモニーボイスの出力音量。" },
            { kTooltipBlend,        "メインボーカルと生成されたハーモニーボイスのバランス。" },
            { kLabelFlex,          "フレックス" },
            { kLabelHumanize,      "人性化" },
            { kLabelVibrato,       "ビブラート" },
            { kLabelAttackBtn,     "アタック" },
            { kLabelAttackRelease, "Rel" },
            { kLabelFormant,       "フォルマント" },
            { kLabelReverb,        "リバーブ" },
            { kLabelMix,           "ミックス" },
            { kLabelHarmony,       "ハーモニー" },
            { kLabelFormantMode,   "フォルマントモード" },
            { kLabelFormantLegacy,  "レガシー" },
            { kLabelFormantMulti,   "マルチフォルマント" },
            { kLabelCorrectionMode, "補正モード" },
            { kLabelModern,         "モダン" },
            { kLabelTransparent,    "トランズペアレント" },
            { kLabelBypass,         "バイパス" },
            { kLabelMidiOut,        "MIDI出力" },
            { kLabelUseVoice,       "ボイス使用" },
            { kLabelSnap,           "スケールにスナップ" },
            { kLabelSnapGrid,       "グリッドにスナップ" },
            { kLabelStepMode,       "ステップモード" },
            { kLabelClear,          "クリア" },
            { kLabelPresets,        "プリセット" },
            { kLabelHelp,           "ヘルプ" },
            { kLabelUpdates,        "アップデート" },
            { kUseVoice,            "ボイス使用" },
            { kLabelHarmonyBtn,     "ハーモニー" },
            { kLabelHarmonyFollow,  "リードに追従" },
            { kLabelHarmonyGainMatch, "ゲインマッチ" },
            { kLabelFormantBtn,     "フォルマント" },
            { kLabelNoiseGate,   "ゲート" },
            { kTooltipNoiseGate, "入力オーディオのノイズゲートを有効/無効にする。" },
            { kLabelUpwardComp,     "Compress" },
            { kTooltipUpwardCompEn,  "アップワードコンプレッションを有効/無効にします：ボイスの小さな部分を持ち上げて、補正の安定を保ちます。" },
            { kTooltipEffectsMore, "フォルマントとディエッサーを表示" },
            { kTooltipHarmonyMore, "Harmonyノブ（Volume、Blend、Formant、Attack）の表示 / 非表示を切り替えます" },
            { kTooltipReverbMore, "ハモリ列とダッキング量の表示/非表示を切り替えます。リード列は表示されたままです。" },
            { kTooltipUpwardCompAmount, "小さな音に対するアップワードコンプレッションの量。" },
            { kLabelThreshold,   "しきい値" },
            { kTooltipThreshold, "ノイズゲートのしきい値（dB）。このレベル以下の信号はミュートされます。" },
            { kLabelReverbBtn,      "リード" },          // the room is named for the voice it carries
            { kLabelPadReverbBtn,   "ハーモニー" },
            { kLabelRoom,           "ルーム" },
            { kLabelHall,           "ホール" },

            { kLabelDuckBtn,        "ダッキンィ" },
            { kLabelLimiterBtn,     "リミッター" },
            { kLabelDouble,         "ダブラー" },
            { kLabelTone,           "音色" },
            { kLabelModernBtn,      "モダン" },
            { kLabelTransparentBtn, "トランスペアレント" },
            { kLabelHardTune,       "ハード" },
            { kLabelMidiTargetBtn,  "MIDIターゲット" },
            { kLabelMidiFollowBadge, "MIDI IN に追従" },
            { kLabelDebug,          "デバッグ" },
            { kLabelAutoScroll,     "自動スクロール" },
            { kLabelMeasures,       "小節" },
            { kLabelMorph,          "モーフ" },
            { kLabelCpu,            "CPU " },
            { kLabelMeterGr,        "GR" },
            { kLabelMeterTrim,      "トリム" },
            { kScaleChromatic,        "クロマティック" },
            { kScaleMajor,            "メジャー" },
            { kScaleMelodicMinor,     "メロディックマイナー" },
            { kScaleHarmonicMinor,    "ハーモニックマイナー" },
            { kScaleNaturalMinor,     "ナチュラルマイナー" },
            { kScaleMajorPentatonic,  "メジャーペンタトニック" },
            { kScaleMinorPentatonic,  "マイナーペンタトニック" },
            { kScaleBlues,            "ブルース" },
            { kScaleDorian,           "ドリアン" },
            { kScalePhrygian,         "フリギアン" },
            { kScaleLydian,           "リディアン" },
            { kScaleMixolydian,       "ミクソリディアン" },
            { kScaleLocrian,          "ロクリアン" },
            { kScaleCustom,           "カスタム" },
            { kHarmonyNone,            "なし" },
            { kHarmony3rdBelow,        "3度下" },
            { kHarmony3rdAbove,        "3度上" },
            { kHarmony3rdBelowAbove,   "3度下+上" },
            { kHarmony4thBelow,        "4度下" },
            { kHarmony4thAbove,        "4度上" },
            { kHarmony4thBelowAbove,   "4度下+上" },
            { kHarmony5thBelow,        "5度下" },
            { kHarmony5thAbove,        "5度上" },
            { kHarmony5thBelowAbove,   "5度下+上" },
            { kHarmony3rdBelow5thAbove, "3度下+5度上" },
            { kHarmony5thBelow3rdAbove, "5度下+3度上" },
            { kHarmonyOctaveBelow,     "オクターブ下" },
            { kHarmonyOctaveAbove,     "オクターブ上" },
            { kHarmonyOctaveBelowAbove, "オクターブ下+上" },
            { kHarmonyVocalStack3,     "ボーカルスタック(3声)" },
            { kHarmonyVocalStack4,     "ボーカルスタック(4声)" },
            { kHarmonyPowerChord,      "パワーコード" },
            { kHarmonyParallel3rd,     "並行3度" },
            { kHarmonyDrone,           "ドローン" },
            { kHarmonyUnison2,         "ユニゾン (2声)" },
            { kHarmonyUnisonOctaves4,  "ユニゾン+オクターブ (4声)" },
            { kVoiceTypeUniversal,    "ユニバーサル" },
            { kVoiceTypeBass,         "バス (E2-E4)" },
            { kVoiceTypeBaritone,     "バリトン (A2-A4)" },
            { kVoiceTypeTenor,        "テノール (C3-C5)" },
            { kVoiceTypeAlto,         "アルト (F3-F5)" },
            { kVoiceTypeSoprano,      "ソプラノ (C4-C6)" },
            { kVoiceTypeLabel,        "声種" },
            { kVoiceTypeRangeFormat,  "%s (%s-%s)" },
            { kTooltipVoiceType,       "ピッチ検出を対象の声域に絞ります。ユニバーサル（既定）はすべての声に対応します。バス／バリトン／テノール／アルト／ソプラノを選ぶと、その声域での検出が正確になります。デエッサーも声に合わせて高い／低い帯域で動きます。" },
            { kLabelVoiceTypeMode,      "声種モード" },
            { kTooltipVoiceTypeMode,    "声種を誰が決めるか。\n  Off      - 手動で選びます。測定は行いません。\n  Suggest  - 歌われる音域を測り、最適な声種を表示します。採用は手動です。\n  Auto     - 安定して測られた声種を適用し、声が範囲を外れると再び広げます。Auto が有効な間は測定が優先されます。" },
            { kVoiceTypeModeOff,        "オフ" },
            { kVoiceTypeModeSuggest,    "提案" },
            { kVoiceTypeModeAuto,       "自動" },
            { kVoiceTypeDetectedFormat, "検出: %s" },
            { kLabelFormantStrategy,  "フォルマント戦略" },
            { kTooltipFormantStrategy,  "補正が声の音色を変える強さ。\n  Subtle   - 音色をほとんど変えず、最も自然です。\n  Balanced - 音色を明るく自然に保ちます。\n  Marked   - 音色をかなり変え、補正の効果が目立ちます。\n  Reactive - ビブラートや小さな音程変化をより速く追従します。\n  Precise  - 音色だけをずらし、濁りを加えません。" },
            { kFormantStrategySubtle,   "微か" },
            { kFormantStrategyBalanced, "均衡" },
            { kFormantStrategyMarked,   "明確" },
            { kFormantStrategyReactive, "反応的" },
            { kFormantStrategyPrecise,  "精密" },
            { kTooltipZoomIn,      "ズームイン" },
            { kTooltipZoomOut,     "ズームアウト" },
            { kTooltipScrollUp,    "上にスクロール" },
            { kTooltipScrollDown,  "下にスクロール" },
            { kTooltipResetView,   "ビューをリセット" },
            { kTooltipSnapToScale,    "スケールにスナップ" },
            { kTooltipSnapToGrid,     "グリッドにスナップ" },
            { kTooltipStepMode,       "ステップモード" },
            { kTooltipClearAll,       "すべてクリア" },
            { kTooltipPresets,        "プリセット管理" },
            { kTooltipMidiOut,        "MIDI出力を有効にする" },
            { kTooltipMidiTarget,    "MIDIターゲットを有効にする（フォロー）: ホールドされたMIDIノートが補正ターゲットを駆動します（声がノートにチューニングされます）。" },
            { kTooltipMidiTargetIcon, "MIDIターゲットを有効にする（フォロー）" },
            { kTooltipCorrection,     "モダン = 積極的な補正。トランスペアレント = やわらかく、推移を保持。ハード = 最も硬いスナップ（スムージングとフォルマント保持なし）。ハードチューン効果向け。" },
            { kTooltipHarmonyEn,      "ハーモニー生成の有効/無効。" },
            { kTooltipHarmonyFollow,   "オン（デフォルト）のとき、ハーモニーボイスはリードボイスに従います：ビブラートやタイミングを保ち、リードと共に動くので、スケールに固定されません。オフのときはすべてのハーモニーノートがスケールに納まります。" },
            { kTooltipHarmonyGainMatch,  "オン（デフォルト）のとき、ハーモニーボイスの音量を下げて、ハーモニーの数にかかわらず全体の音量がボーカルだけの音量に収まるようにします。主ボイスの音量には影響しません。" },
            { kTooltipHarmonyAttack,  "ハーモニーアタック：ボイスごとのフェードイン持続時間。より滑らかで段階的なハーモニーの立ち上がり。ノイズゲートがオンのとき、アタックはゲートに追従します。" },
            { kTooltipHarmonyFormant, "ハーモニーボイスのフォルマントシフト（半音）" },
            { kTooltipDoubleAmount,  "リードボイスのステレオダブラー：少しピッチがずれ、少し遅れたコピーを反対側に置きます。ハーモニーOFFでも使えます。" },
            { kTooltipDoubleEn,       "ダブラーの効果を有効/無効にします。オフにしても量は保持されます。" },
            { kLabelDeesser,          "歯擦音" },
            { kTooltipDeesserEnable,  "補正済みのリード音声のサ行音（s, sh, t）を和らげます。オフでは音声はそのままです。" },
            { kTooltipDeesserAmount,  "デエッサーの強さです。トリガーレベルと減衰量を同時に設定します。0%は何も変化せず、100%が最も深く減衰します。" },
            // サチュレーション：マスター出力へのソフトドライブ。命名はドライブ／ウォームのまま、「テープ」とは呼びません。
            { kLabelSaturation,          "飽和" },
            { kTooltipSaturationEnable,   "ボイスにソフトなドライブを加えます：音に芯と迫力が増します。オフでは信号はそのままです。" },
            { kTooltipSaturationDrive,   "ソフトクリッパーの強さ：0%は透明、100%が最も強い。上げてもレベルは自動的に保たれます。" },
            { kTooltipSaturationWarmth,  "ドライブが生む倍音の温かみ：0%は明るいまま、100%は丸めます。" },
            { kTooltipDelayFeedback,     "各エコーをディレイへ戻す量：0%なら一度だけ繰り返し、100%ではエコーが積み上がります。" },
            { kTooltipDelayDivision,     "エコーの長さ（ホストのテンポに同期した音符値、短い順）：1/8T、1/8、1/4T、1/8D、1/4、1/2T、1/4D、1/2、1/2D拍（D＝付点、T＝三連符）。値が短いほど反復が詰まります。" },
            { kTooltipDelayMix,          "エコーをどの程度混ぜるか：0%なら声はそのまま、100%ならエコーのみ。" },
            { kTooltipDelayEn,           "ディレイを有効/無効にします：テンポに合わせたエコーが声に付き、反復が左右に交互に広がります。" },
            { kLabelSaturationDrive,     "ドライブ" },
            { kLabelSaturationWarmth,    "ウォーム" },
            // Delay captions. Division items are musical fractions and stay untranslated.
            { kLabelDelay,              "ディレイ" },
            { kLabelDelayDivision,      "ディヴィジョン" },
            { kLabelDelayMix,           "ミックス" },
            { kLabelDelayFeedback,      "フィードバック" },
            { kTooltipLeadReverbEn,    "リードのリバーブのオン/オフ。オンにすると下の2つのツマミ（ルームとホール）の値がそのまま効きます。最初から歌いやすい値に設定してあるので、すぐに歌えます。オフでは何も送られず、声は完全にドライのままです。" },
            { kTooltipHarmonyReverbEn, "ハモリのリバーブのオン/オフ。ハモリにはリードとは別のルーム/ホールの量があり、リードより広い空間に置けます。" },
            { kTooltipLeadRoom,        "リードを短いルーム（残響約1.2秒）へ送る量。近くて自然な空間が加わります。ドライの声は下がらないので、上げても声が小さくなることはありません。" },
            { kTooltipLeadHall,         "リードを長いホール（約2.4秒）へ送る量。声の音量はそのままで、ホールは後ろに余韻を足すだけです。" },
            { kTooltipHarmonyRoom,     "ハモリを短いルームへ送る量。少しでリードと同じ近い空間にそろいます。" },
            { kTooltipHarmonyHall,     "ハモリを長いホールへ送る量。ハモリはこれをよく受け止め、リードと張り合わずに下で厚みを出します。" },
            { kTooltipReverbDucking,   "歌っている間だけリバーブをどれだけ下げるか。0では動かず、100%では声が大きいとき最大12dB下がります。ゲートで余韻を切らずに歌詞が明瞭になります。追従するのは補正後のリードで、ノイズゲートではありません。" },
            { kTooltipLimiterEn,       "出力のピーク・リミッター：クリップさせずにピークを抑えます。信号に遅延は加えません。" },
            { kTooltipOutputTrim,     "出力トリム（dB）：リミッターの前に掛かるゲイン。和声のバランスを変えずにプラグインのレベルをミックスに合わせます。" },
            { kTooltipOutputMeter,    "バー：プラグインから出ていくレベル。赤：リミッターが下げる量。トリム：出力トリム。" },
            { kTooltipFormant,        "フォルマントシフトの有効/無効。" },
            { kTooltipFlexTune,       "デッドバンド(セント): この範囲内のピッチは補正されません。" },
            { kTooltipHumanize,       "補正時に追加されるランダムなピッチ変動(セント)。" },
            { kTooltipVibrato,        "ビブラート保持 (0-100 %): 平滑化した中心ピッチに対して補正するため、音符をスケールに合わせつつビブラートの変動を維持します。" },
            { kTooltipAttack,           "音符の開始部分で補正を緩め、各音符の自然なアタックを保ちます。" },
            { kTooltipAttackRelease,   "アタックリリース (ms): アタック後に補正が完全に戻るまでの時間。" },
            { kTooltipKeySource,         "検出がオンのときのキーの取得元：自動（入力を解析）、OpenVoxKey（OpenVoxKeyアプリから送られるキー）、またはサイドチェーン（サイドチェーン入力を解析）。" },
            { kTooltipKeyDetect,          "キー/スケール検出：オンのとき、キーとスケールを自動検出します。取得元：自動（入力を解析）、OpenVoxKey（OpenVoxKeyアプリから送られるキー）、またはサイドチェーン（サイドチェーン入力を解析）。オフのときは自分でキーとスケールを選びます。" },
            { kTooltipCompanionGroup,   "コンパニオンのグループ文字。キーを受け取る OpenVoxKey インスタンスと一致させてください (A-D)。" },
            { kTooltipToneColor,      "シンセハーモニーの音色。" },
            { kTooltipAB,             "A/B: スロットAとBを切り替え。右クリックで保存。" },
            { kTooltipReset,          "再生位置をリセット。" },
            { kTooltipCheckUpdates,   "GitHubで最新のOpenVoxTunerリリースを確認。" },
            { kTooltipMorphDrag,      "スロットA（左）とスロットB（右）の間でモーフするにはドラッグ。\nダブルクリックで50%にスナップ。\n右クリックでオプション。" },
            { kTooltipMorphLabel,     "2つのプラグイン状態の間でモーフ。AまたはBをクリックしてスロットを設定し、スライダーをドラッグ。" },
            { kTooltipResetTransportDetail, "再生位置をリセット。\n内部のタイムラインオフセットをリセット（スタンドアロン/クラシックVST3で有用）。" },
            { kTooltipBypassIcon,     "オーディオ処理をバイパス。\n有効時、補正なしでオーディオが通過。" },
            { kTooltipMidiOutIcon,    "MIDI出力を有効にする" },
            { kTooltipMenuOptions,    "OpenVoxTunerオプション" },
            { kTooltipDebugWindow,    "デバッグウィンドウを開く：MIDIログ、アタック/リリーステスト" },
            { kTooltipUpdateAvailable, "最新のOpenVoxTunerリリースを開く。" },
            { kTooltipUpdateReleases, "OpenVoxTunerリリースページを開く。" },
            { kTooltipAbSlotA,        "クリック：スロットAをロード。右クリック：現在の状態を保存。" },
            { kTooltipAbSlotB,        "クリック：スロットBをロード。右クリック：現在の状態を保存。" },
            { kTooltipAutoScroll,     "再生中にエディタビューを自動スクロール" },
            { kTooltipPresetGallery,  "プリセットギャラリーを開く" },
            { kTooltipUndo,           "元に戻す (Ctrl+Z)" },
            { kTooltipRedo,           "やり直す (Ctrl+Y)" },
            { kLabelUndo,             "元に戻す" },
            { kLabelRedo,             "やり直す" },
            { kTooltipPluginPreset,      "プラグインプリセット" },
            { kTooltipPluginPresetPrev,  "前のプリセット" },
            { kTooltipPluginPresetNext,  "次のプリセット" },
            { kTooltipPluginPresetSave,  "プラグインプリセットを保存" },
            { kButtonPianoRoll,       "ピアノロール" },
            { kTooltipPianoRoll,      "ピアノロール編集モードを切り替え (鍵盤の列にスナップした音符)" },
            { kLegendInput,           "入力" },
            { kLegendOutput,          "出力" },
            { kLegendHarmony,         "ハーモニー" },
            { kLegendScrollHint,      "ホイール: スクロール" },
            { kLegendZoomHint,        "Ctrl+ホイール: ズーム" },
            { kLegendInTune,          "音程正確" },
            { kStatusChecking,        "確認中..." },
            { kStatusUpdateAvailable, "アップデート可能" },
            { kStatusUpToDate,        "最新です" },
            { kStatusUpdateFailed,    "アップデート確認失敗" },
            { kStatusUpdatePrefix,    "アップデート " },
            { kHelpTitle,             "キーボードショートカットとマウス操作" },
            { kHelpCloseHint,         "クリックして閉じる" },
            { kHelpMouseWheel,        "縦にスクロール（ピッチ）" },
            { kHelpCtrlWheel,         "ズームイン/アウト" },
            { kHelpClickDrag,         "カーブポイントを移動" },
            { kHelpDoubleClick,       "新しいカーブポイントを追加" },
            { kHelpRightClick,        "カーブポイントを削除" },
            { kHelpCopy,              "選択ポイントをコピー" },
            { kHelpPaste,             "コピーしたポイントを貼り付け" },
            { kHelpDelete,            "選択ポイントを削除" },
            { kHelpUndo,              "元に戻す" },
            { kHelpRedo,              "やり直す" },
            { kHelpToggleHelp,        "このヘルプを表示/非表示" },
            { kHelpScope,             "ショートカットはカーブエディタにフォーカスがある時のみ有効" },
            { kDlgExport,             "エクスポート" },
            { kDlgExportPng,          "現在のビューをPNGにエクスポート" },
            { kDlgExportNotFound,     "エクスポートするコンポーネントが見つかりません。" },
            { kDlgImageSaved,         "画像を保存しました:\n" },
            { kDlgImageFailed,        "画像の保存に失敗しました。" },
            { kDlgSavePreset,         "プリセットを保存" },
            { kDlgSavePresetDesc,     "現在のカーブエディタ設定をカスタムプリセットとして保存。" },
            { kDlgSavePluginPreset,    "プラグインプリセットを保存" },
            { kDlgSavePluginPresetDesc, "現在のプラグイン設定をカスタムプリセットとして保存。" },
            { kDlgSave,               "保存" },
            { kDlgInvalidName,        "無効な名前" },
            { kDlgEmptyName,          "プリセット名は空にできません。" },
            { kDlgOverwrite,          "プリセットを上書きしますか？" },
            { kDlgOverwriteDesc,      "この名前のプリセットが既に存在します。\n上書きしますか？" },
            { kDlgOverwriteBtn,       "上書き" },
            { kDlgPresetSaved,        "プリセットを保存しました" },
            { kDlgPresetSavedDesc,    "カスタムプリセットを保存しました:\n" },
            { kDlgSaveFailed,         "保存失敗" },
            { kDlgSaveFailedDesc,     "プリセットファイルを書き込めませんでした。" },
            { kDlgDeletePreset,       "プリセットを削除しますか？" },
            { kDlgDeletePresetDesc,   "このカスタムプリセットを完全に削除しますか？\n" },
            { kDlgDelete,             "削除" },
            { kDlgDeleteFailed,       "削除失敗" },
            { kDlgDeleteFailedDesc,   "プリセットファイルを削除できませんでした。権限を確認してください。" },
            { kDlgPresetDeleted,      "プリセットを削除しました" },
            { kDlgPresetDeletedDesc,  "カスタムプリセットを削除しました:\n" },
            { kDlgMidiLearn,          "MIDI学習" },
            { kDlgMidiLearnDesc,      "MIDIコントローラーを動かしてこのパラメータに割り当て。\nEscapeでキャンセル。" },
            { kDlgOk,                 "OK" },
            { kDlgDelete_,            "削除" },
            { kMidiLearnSpeed,        "スピード" },
            { kMidiLearnAmount,       "量" },
            { kMidiLearnFormant,      "フォルマント" },
            { kMidiLearnLeadRoom,      "リード ルーム" },
            { kMidiLearnLeadHall,      "リード ホール" },
            { kMidiLearnHarmonyRoom,   "ハモリ ルーム" },
            { kMidiLearnHarmonyHall,   "ハモリ ホール" },
            { kMidiLearnReverbDucking, "リバーブ ダッキング" },
            { kMidiLearnOutputTrim,   "出力トリム" },
            { kMidiLearnFlexTune,     "FlexTune" },
            { kMidiLearnHumanize,     "人性化" },
            { kMidiLearnVibrato,       "ビブラート" },
            { kMidiLearnAttack,        "アタック" },
            { kMidiLearnAttackRelease, "アタック リリース" },
            { kMidiLearnAttack,         "アタック" },
            { kMidiLearnAttackRelease,  "アタックRel" },
            { kMidiLearnHarmonyGain,  "ハーモニー音量" },
            { kMidiLearnHarmonyBlend, "ハーモニーブレンド" },
            { kMidiLearnHarmonyTone,  "ハーモニー音色" },
            { kMidiLearnDelayMix,     "ディレイミックス" },
            { kFrameTitleCorrection,   "補正" },
            { kFrameTitleKeyScale,     "キーとスケール" },
            { kFrameTitleEffects,      "エフェクト" },
            { kFrameTitleReverb,       "リバーブ" },
            { kFrameTitleHarmony,      "ハーモニー" },
            { kHintScrollZoom,        "ホイール: スクロール | " },
            { kHintZoom,              "+ホイール: ズーム" },
            { kHintAddPoint,          "ダブルクリック: ポイント追加 | 右クリック: カーブプリセット" },
            { kHintLiveMode,          "ライブモード: カーブエディタに切り替えて編集" },
        };

        static const std::unordered_map<std::string, const char*> chinese = {
            { kMenuTheme,          "主题" },
            { kMenuDarkTheme,      "深色主题" },
            { kMenuLightTheme,     "浅色主题" },
            { kMenuLanguage,       "语言" },
            { kMenuLatency,        "延迟" },
            { kMenuMidiOut,        "MIDI 输出" },
            { kMenuMidiTarget,     "\u8c03\u97f3\u8ddf\u968fMIDI\u8f93\u5165" },
            { kMenuTuningType,     "调音类型" },
            { kMenuModern,         "现代" },
            { kMenuTransparent,    "透明" },
            {kMenuPitchDetection, "音高检测" },
            { kMenuFormantMode,    "共振峰模式" },
            { kMenuFormantLegacy,  "传统" },
            { kMenuFormantMulti,   "多共振峰" },
            { kMenuCheckUpdates,   "检查更新" },
            { kMenuResetDefault,   "恢复默认" },
            { kMenuBypass,         "旁路" },
            { kMenuExportImage,    "导出为图片..." },
            { kMenuInterface,     "\u754c\u9762" },
            { kMenuAdvanced,      "\u9ad8\u7ea7" },
            { kMenuAudioMidiSetup, "\u97f3\u9891/MIDI \u8bbe\u7f6e" },
            { kMenuLowLatency,     "低延迟" },
            { kMenuQuality,        "质量" },
            { kMenuSafe,           "安全" },
            { kMenuDirectMonitoring, "直接监听" },
            { kMenuLatencyFast,    "快速" },
            { kMenuLatencyStandard, "标准" },
            { kMenuLatencyHigh,    "高品质" },
            { kMenuYinActive,      "YIN（激活）" },
            { kMenuShowWaveform,   "显示波形" },
            { kMenuWaveformDisplay, "波形显示" },
            { kMenuWaveformLine,   "线条" },
            { kMenuWaveformMirror, "镜像" },
            { kMenuWaveformSpectral, "频谱" },
            { kMenuMidiLearn,      "MIDI 学习" },
            { kMenuChordDetection, "和弦检测" },
            { kMenuKeyboardShortcuts, "Keyboard Shortcuts" },
            { kMenuConfirmReset,   "确认重置" },
            { kMenuGuidedTour, "引导教程" },
            { kTourBack, "返回" },
            { kTourNext, "下一步" },
            { kTourFinish, "完成" },
            { kTourSkip, "跳过" },
            { kTourStep1Title, "实时聆听或曲线编辑" },
            { kTourStep1Body, "使用此开关在实时模式（演唱并聆听修正）和曲线编辑器（亲手绘制修正）之间切换。" },
            { kTourStep2Title, "调性与音阶" },
            { kTourStep2Body, "在此选择歌曲的调性和音阶。开启检测后，OpenVoxTuner 会根据您的演唱或侧链自动查找。" },
            { kTourStep3Title, "速度与力度" },
            { kTourStep3Body, "这两个旋钮是修正的核心：Speed 决定音高被拉向音阶的速度，Amount 决定强度。旁边的开关选择修正的性格。" },
            { kTourStep4Title, "和声" },
            { kTourStep4Body, "打开和声，然后选择和声声部如何跟随您的演唱 — 从单个三度到多达 22 种完整和弦。" },
            { kTourStep5Title, "曲线编辑器与导入" },
            { kTourStep5Body, "在这里您可以亲手绘制修正，并逐音调整检测到的曲线。您也可以将 MIDI 或音频文件拖放到编辑器任意位置，将其演唱音符变成曲线。" },
            { kMenuCancel,         "取消" },
            { kMenuDebugWindow,    "调试窗口" },
            { kMenuMorphSetSource, "设置源（当前）" },
            { kMenuMorphSetTargetA, "从 A/B 槽 A 设置目标" },
            { kMenuMorphSetTargetB, "从 A/B 槽 B 设置目标" },
            { kMenuMorphAtoB,      "变形 A → B" },
            { kMenuMorphUndo,      "撤销变形" },
            { kMenuMorphReset,     "重置变形" },
            { kMenuSavePresetAs,   "保存预设为..." },
            { kMenuDeletePreset,    "删除..." },
            { kMenuFactory,        "出厂" },
            { kMenuCustom,         "自定义" },
            { kMenuSavePluginPresetAs, "将插件预设另存为..." },
            { kMenuDeletePluginPreset, "删除..." },
            { kMenuCleanCurves,    "清理曲线" },
            { kMenuResetPlayhead,  "重置播放头" },
            { kMenuCurvePresets,   "曲线预设" },
            { kMenuAutoScroll,     "自动滚动" },
            { kMenuPresetGallery,  "预设画廊" },
            { kMenuShowInputTrace, "显示输入轨迹" },
            { kMenuShowHarmoniesTrace, "\u663e\u793a\u548c\u58f0\u8f68\u8ff9" },
            { kMenuLoopPlayhead,   "循环播放头（小节）" },
            { kMenuImportMidi,    "导入MIDI..." },
            { kMenuTooltipDelay,   "工具提示延迟" },
            { kLabelTooltipDelaySlow,   "慢" },
            { kLabelTooltipDelayNormal, "普通" },
            { kLabelTooltipDelayFast,   "快" },
            { kMenuTempo,          "速度" },
            { kMidiDialogTitle,    "导入MIDI" },
            { kMidiErrorCannotOpen, "无法打开MIDI文件。" },
            { kMidiErrorInvalid,   "无效的MIDI文件格式。" },
            { kMidiErrorTooFew,    "MIDI文件包含少于2个音符。" },
            { kMidiErrorWrongTab,  "请先切换到曲线编辑器选项卡。" },
            { kMidiStrategy,       "策略：" },
            { kMidiChannel,        "通道：" },
            { kMidiStrategyHighest, "最高音（主旋律）" },
            { kMidiStrategyLowest,  "最低音（贝斯线）" },
            { kMidiStrategyLoudest, "最强音（按力度）" },
            { kMidiStrategyChannel, "指定MIDI通道" },
            { kMidiBtnImport,      "导入" },
            { kMenuImportAudio,    "导入音频..." },
            { kAudioDialogTitle,   "导入音频" },
            { kAudioErrorWrongTab, "请先切换到曲线编辑器选项卡，再导入音频文件。" },
            { kAudioErrorNoNotes,  "此音频文件中未检测到歌声音高。" },
            { kAudioErrorTooFew,   "该音频文件检测到的音符少于2个。" },
            { kAudioDuration,      "时长：" },
            { kAudioSampleRate,    "采样率：" },
            { kAudioChannels,      "声道：" },
            { kAudioNotesDetected, "检测到的音符：" },
            { kAudioSnapToScale,   "吸附到音阶" },
            { kAudioFormatsHint,   "支持的格式：WAV、AIFF、FLAC、OGG（不支持MP3）。" },
            { kAudioBtnImport,     "导入" },
            { kTooltipCurveOptions, "曲线编辑器选项" },
            { kTooltipPlay,        "播放（启动独立时间轴）" },
            { kTooltipStop,        "停止（冻结独立时间轴以进行编辑）" },
            { kTooltipRewind,      "回到起点（将播放头重置到开头）" },
            { kTabLive,            "实时" },
            { kTabCurveEditor,     "曲线编辑器" },
            { kLabelSpeed,         "速度（毫秒）" },
            { kLabelAmount,        "量" },
            { kLabelScale,         "音阶" },
            { kLabelRoot,          "根音" },
            { kLabelKeySource,     "调性源" },
            { kLabelCompanionGroup, "组" },
            { kLabelKeyDetect,      "调性/音阶检测" },
            { kLabelVolume,        "音量" },
            { kLabelBlend,         "混合" },
            { kTooltipSpeed,        "校正速度（毫秒）。数值越小，音高跟踪越快。" },
            { kTooltipAmount,       "校正量（0% = 自然，100% = 完全校正到目标）。" },
            { kTooltipAdvanced,      "显示/隐藏高级校正旋钮（Humanize、Vibrato）。" },
            { kTooltipVolume,       "和声输出音量。" },
            { kTooltipBlend,        "主唱与生成的和声之间的平衡。" },
            { kLabelFlex,          "灵活" },
            { kLabelHumanize,      "人性化" },
            { kLabelVibrato,       "颤音" },
            { kLabelAttackBtn,     "起音" },
            { kLabelAttackRelease, "释放" },
            { kLabelFormant,       "共振峰" },
            { kLabelReverb,        "混响" },
            { kLabelMix,           "混合" },
            { kLabelHarmony,       "和声" },
            { kLabelFormantMode,   "共振峰模式" },
            { kLabelFormantLegacy,  "传统" },
            { kLabelFormantMulti,   "多共振峰" },
            { kLabelCorrectionMode, "校正模式" },
            { kLabelModern,         "现代" },
            { kLabelTransparent,    "透明" },
            { kLabelBypass,         "旁路" },
            { kLabelMidiOut,        "MIDI 输出" },
            { kLabelUseVoice,       "使用声部" },
            { kLabelSnap,           "吸附到音阶" },
            { kLabelSnapGrid,       "吸附到网格" },
            { kLabelStepMode,       "步进模式" },
            { kLabelClear,          "清除" },
            { kLabelPresets,        "预设" },
            { kLabelHelp,           "帮助" },
            { kLabelUpdates,        "更新" },
            { kUseVoice,            "使用声部" },
            { kLabelHarmonyBtn,     "和声" },
            { kLabelHarmonyFollow,  "跟随主唱" },
            { kLabelHarmonyGainMatch, "增益匹配" },
            { kLabelFormantBtn,     "共振峰" },
            { kLabelNoiseGate,      "Gate" },
            { kTooltipNoiseGate,    "启用/禁用输入音频的噪声门。" },
            { kLabelUpwardComp,      "Compress" },
            { kTooltipUpwardCompEn,   "启用/禁用向上压缩：提升嗓音中较弱的段落，让校正保持稳定。" },
            { kTooltipEffectsMore, "显示共振峰和去寴音。" },
            { kTooltipHarmonyMore, "显示/隐藏 Harmony 旋钮（Volume、Blend、Formant、Attack）。" },
            { kTooltipReverbMore, "显示 / 隐藏和声列和闪避量；主唱列保持可见。" },
            { kTooltipUpwardCompAmount, "应用于较弱段落的向上压缩量。" },
            { kLabelThreshold,      "阈值" },
            { kTooltipThreshold,    "噪声门阈值（dB）。低于此电平的信号将被静音。" },
            { kLabelReverbBtn,      "主唱" },          // lead term unified on 主唱: the room is named for the voice it carries
            { kLabelPadReverbBtn,   "和声" },
            { kLabelRoom,           "房间" },
            { kLabelHall,           "大厅" },

            { kLabelDuckBtn,        "闪降" },
            { kLabelLimiterBtn,     "限制器" },
            { kLabelDouble,         "加倍器" },
            { kLabelTone,           "音色" },
            { kLabelModernBtn,      "现代" },
            { kLabelTransparentBtn, "透明" },
            { kLabelHardTune,       "硬调" },
            { kLabelMidiTargetBtn,  "MIDI 目标" },
            { kLabelMidiFollowBadge, "跟随 MIDI 输入" },
            { kLabelDebug,          "调试" },
            { kLabelAutoScroll,     "自动滚动" },
            { kLabelMeasures,       "小节" },
            { kLabelMorph,          "变形" },
            { kLabelCpu,            "CPU " },
            { kLabelMeterGr,        "GR" },
            { kLabelMeterTrim,      "微调" },
            { kScaleChromatic,        "半音" },
            { kScaleMajor,            "大调" },
            { kScaleMelodicMinor,     "旋律小调" },
            { kScaleHarmonicMinor,    "和声小调" },
            { kScaleNaturalMinor,     "自然小调" },
            { kScaleMajorPentatonic,  "大调五声" },
            { kScaleMinorPentatonic,  "小调五声" },
            { kScaleBlues,            "布鲁斯" },
            { kScaleDorian,           "多利亚" },
            { kScalePhrygian,         "弗里几亚" },
            { kScaleLydian,           "利底亚" },
            { kScaleMixolydian,       "混合利底亚" },
            { kScaleLocrian,          "洛克里亚" },
            { kScaleCustom,           "自定义" },
            { kHarmonyNone,            "无" },
            { kHarmony3rdBelow,        "下方三度" },
            { kHarmony3rdAbove,        "上方三度" },
            { kHarmony3rdBelowAbove,   "下方+上方三度" },
            { kHarmony4thBelow,        "下方四度" },
            { kHarmony4thAbove,        "上方四度" },
            { kHarmony4thBelowAbove,   "下方+上方四度" },
            { kHarmony5thBelow,        "下方五度" },
            { kHarmony5thAbove,        "上方五度" },
            { kHarmony5thBelowAbove,   "下方+上方五度" },
            { kHarmony3rdBelow5thAbove, "下方三度+上方五度" },
            { kHarmony5thBelow3rdAbove, "下方五度+上方三度" },
            { kHarmonyOctaveBelow,     "下方八度" },
            { kHarmonyOctaveAbove,     "上方八度" },
            { kHarmonyOctaveBelowAbove, "下方+上方八度" },
            { kHarmonyVocalStack3,     "人声叠加（3 声部）" },
            { kHarmonyVocalStack4,     "人声叠加（4 声部）" },
            { kHarmonyPowerChord,      "强力和弦" },
            { kHarmonyParallel3rd,     "平行三度" },
            { kHarmonyDrone,           "持续音" },
            { kHarmonyUnison2,         "齐唱（2 声部）" },
            { kHarmonyUnisonOctaves4,  "齐唱+八度（4 声部）" },
            { kVoiceTypeUniversal,    "通用" },
            { kVoiceTypeBass,         "低音 (E2-E4)" },
            { kVoiceTypeBaritone,     "男中音 (A2-A4)" },
            { kVoiceTypeTenor,        "男高音 (C3-C5)" },
            { kVoiceTypeAlto,         "女低音 (F3-F5)" },
            { kVoiceTypeSoprano,      "女高音 (C4-C6)" },
            { kVoiceTypeLabel,        "声乐类型" },
            { kVoiceTypeRangeFormat,  "%s (%s-%s)" },
            { kTooltipVoiceType,       "将音高检测限制到某一种声部。通用(默认)适合所有嗓音。选择低音/男中音/男高音/女低音/女高音，可让该声部的检测更准确。齿音消除器也会随之在更高或更低的频段工作。" },
            { kLabelVoiceTypeMode,      "声部模式" },
            { kTooltipVoiceTypeMode,    "由谁决定声部。\n  Off      - 手动选择，不做测量。\n  Suggest  - 测量歌唱音域并显示合适的声部，采用由你手动完成。\n  Auto     - 测得稳定的声部会被应用，嗓音超出范围时会重新放宽。Auto 开启期间以测量为准。" },
            { kVoiceTypeModeOff,        "关闭" },
            { kVoiceTypeModeSuggest,    "建议" },
            { kVoiceTypeModeAuto,       "自动" },
            { kVoiceTypeDetectedFormat, "检测: %s" },
            { kLabelFormantStrategy,  "共振峰策略" },
            { kTooltipFormantStrategy,  "校正对嗓音音色的改变程度。\n  Subtle   - 几乎不改变音色，最自然。\n  Balanced - 保持音色清晰自然。\n  Marked   - 改变音色更多，校正效果更明显。\n  Reactive - 更快跟随颤音和细微的音高变化。\n  Precise  - 只移动音色，不增添染色。" },
            { kFormantStrategySubtle,   "微妙" },
            { kFormantStrategyBalanced, "均衡" },
            { kFormantStrategyMarked,   "明显" },
            { kFormantStrategyReactive, "灵敏" },
            { kFormantStrategyPrecise,  "精准" },
            { kTooltipZoomIn,      "放大（范围更窄）" },
            { kTooltipZoomOut,     "缩小（范围更宽）" },
            { kTooltipScrollUp,    "上滚（更高音高）" },
            { kTooltipScrollDown,  "下滚（更低音高）" },
            { kTooltipResetView,   "重置缩放和滚动" },
            { kTooltipSnapToScale,    "将曲线点吸附到音阶音" },
            { kTooltipSnapToGrid,     "将曲线点吸附到节拍网格" },
            { kTooltipStepMode,       "音符之间的阶梯插值" },
            { kTooltipClearAll,       "清除所有曲线点" },
            { kTooltipPresets,        "管理曲线预设" },
            { kTooltipMidiOut,        "启用 MIDI 输出" },
            { kTooltipMidiTarget,    "启用 MIDI 目标（跟随）：一个被按下的 MIDI 音符将驱动校正目标（声音调到该音符）。" },
            { kTooltipMidiTargetIcon, "启用 MIDI 目标（跟随）" },
            { kTooltipCorrection,     "现代 = 激进校正。透明 = 更柔和，保留过渡。硬调 = 最硬朗的贴合（无平滑、无共振峰保留），用于硬调音效果。" },
            { kTooltipHarmonyEn,      "启用/禁用和声生成。" },
            { kTooltipHarmonyFollow,   "开启时（默认），和声声部跟随主唱：保留主唱的颤音和时值，随主唱一起移动，而不是锁定在音阶上。关闭时，每个和声音符都停在音阶上。" },
            { kTooltipHarmonyGainMatch,  "开启时（默认），和声声部会被降低，使总输出音量与单独演唱时相同，无论有多少个和声声部。主唱本身不受影响。" },
            { kTooltipHarmonyAttack,  "和声起音：每个声部的淡入持续时间。更柔和、渐进的和声起始。噪声门开启时，起音跟随门控。" },
            { kTooltipHarmonyFormant, "和声声部的共振峰偏移（半音）" },
            { kTooltipDoubleAmount,  "主唱声部的立体声加倍：一份略微失谐、略微延迟的副本，放在另一侧。关闭和声时同样有效。" },
            { kTooltipDoubleEn,       "启用/禁用立体声加倍器。关闭时数值保持不变。" },
            { kLabelDeesser,          "齿音消除" },
            { kTooltipDeesserEnable,  "柔化已修正主声部的齿音（s、sh、t）。关闭时声音保持原样。" },
            { kTooltipDeesserAmount,  "齿音消除强度：同时设定触发电平和衰减深度。0% 无变化，100% 最深。" },
            // 饱和：主输出上的柔和驱动。命名保持 drive / warmth，绝不写成「磁带」。
            { kLabelSaturation,          "饱和" },
            { kTooltipSaturationEnable,   "为主唱加上柔和的驱动：声音更有力度和穿透力。关闭时信号保持原样。" },
            { kTooltipSaturationDrive,   "软削波的强度：0% 为透明，100% 最强。提高时电平会自动保持。" },
            { kTooltipSaturationWarmth,  "驱动所产生的谐波的温暖度：0% 保持明亮，100% 使其圆润。" },
            { kTooltipDelayFeedback,     "每次回声送回延迟的比例：0% 只重复一次，100% 则回声不断叠加。" },
            { kTooltipDelayDivision,     "回声长度，以跟随宿主节拍的音符值表示（由短到长）：1/8T、1/8、1/4T、1/8D、1/4、1/2T、1/4D、1/2、1/2D 拍（D＝附点，T＝三连音）。音符值越短，反复越密。" },
            { kTooltipDelayMix,          "混入多少回声：0% 保留干声，100% 只剩回声。" },
            { kTooltipDelayEn,           "启用/禁用延迟：跟随节拍的回声，反复声在左右两侧交替展开。" },
            { kLabelSaturationDrive,     "驱动" },
            { kLabelSaturationWarmth,    "温暖" },
            // Delay captions. Division items are musical fractions and stay untranslated.
            { kLabelDelay,              "延迟" },
            { kLabelDelayDivision,      "分音" },
            { kLabelDelayMix,           "混合" },
            { kLabelDelayFeedback,      "反馈" },
            { kTooltipLeadReverbEn,    "主唱的混响开关。打开后，下面两个旋钮（房间和大厅）的数值立即生效——它们已经预设为适合演唱的数值，打开即可开唱。关闭时不发送任何信号，人声保持完全干声。" },
            { kTooltipHarmonyReverbEn, "和声的混响开关。和声有自己的房间/大厅数值，与主唱分开，因此和声可以比主唱处在更宽的空间里。" },
            { kTooltipLeadRoom,        "主唱送入短房间（约 1.2 秒余音）的量。它增加近处自然的空间感；干声保持满电平，调大不会让人声变小。" },
            { kTooltipLeadHall,         "主唱送入长大厅（约 2.4 秒）的量。声音本身音量不变，大厅只在后面加上一段尾音。" },
            { kTooltipHarmonyRoom,     "和声送入短房间的量。稍微加一点就能让和声和主唱处在同一个近处空间。" },
            { kTooltipHarmonyHall,     "和声送入长大厅的量。和声很吃这一项：它在主唱下方获得体积感，而不会和主唱抢位置。" },
            { kTooltipReverbDucking,   "演唱时混响后退多少：0 时完全不动，100% 时人声越大最多下降 12 dB。这样歌词清楚，又不用门限把余音切断。跟随的是校正后的主唱，不是噪声门。" },
            { kTooltipLimiterEn,       "输出峰值限制器：收住峰值而不是任其削波。不会给信号增加延迟。" },
            { kTooltipOutputTrim,     "输出微调（dB）：限制器之前的增益。用于让插件贴合混音，而不改变和声平衡。" },
            { kTooltipOutputMeter,    "条：离开插件的电平。红色：限制器压下的量。微调：你的输出微调。" },
            { kTooltipFormant,        "启用/禁用共振峰偏移。" },
            { kTooltipFlexTune,       "死区（音分）：此范围内的输入音高保持不校正。" },
            { kTooltipHumanize,       "随机音高波动（音分），在校正应用时添加。" },
            { kTooltipVibrato,        "颤音保留（0-100%）：针对平滑的中心音高进行校正，使颤音调制保留，同时音符仍吸附到音阶。" },
            { kTooltipAttack,           "在音符起音处放松校正，保留每个音符的自然起音。" },
            { kTooltipAttackRelease,   "起音释放（毫秒）：起音后校正恢复到完全所需时长。" },
            { kTooltipKeySource,         "检测开启时调性的来源：Auto（分析输入）、OpenVoxKey（来自 OpenVoxKey 配套应用发送的调性）、或 Sidechain（分析侧链输入）。" },
            { kTooltipKeyDetect,          "调性/音阶检测：开启时自动检测调性和音阶。来源：Auto（分析输入）、OpenVoxKey（来自 OpenVoxKey 配套应用发送的调性）、或 Sidechain（分析侧链输入）。关闭时由你自己选择调性和音阶。" },
            { kTooltipCompanionGroup,   "配套组字母。必须与你要接收调性的 OpenVoxKey 实例匹配（A-D）。" },
            { kTooltipToneColor,      "合成器和声的音色。" },
            { kTooltipAB,             "A/B：点击在槽 A 和 B 之间切换。右键保存当前状态。" },
            { kTooltipReset,          "重置播放头。" },
            { kTooltipCheckUpdates,   "在 GitHub 上检查最新的 OpenVoxTuner 版本。" },
            { kTooltipMorphDrag,      "拖动以在槽 A（左）和槽 B（右）之间变形。\n双击吸附到 50%。\n右键查看选项。" },
            { kTooltipMorphLabel,     "在两个插件状态之间变形。点击 A 或 B 设置槽，然后拖动滑块。" },
            { kTooltipResetTransportDetail, "重置播放头。\n重置内部时间轴偏移（在独立版/经典 VST3 中有用）。" },
            { kTooltipBypassIcon,     "旁路音频处理。\n启用时，音频不经校正直接通过。" },
            { kTooltipMidiOutIcon,    "启用 MIDI 输出" },
            { kTooltipMenuOptions,    "OpenVoxTuner 选项" },
            { kTooltipDebugWindow,    "打开调试窗口：MIDI 日志、起音/释放测试" },
            { kTooltipUpdateAvailable, "打开最新的 OpenVoxTuner 版本。" },
            { kTooltipUpdateReleases, "打开 OpenVoxTuner 发布页面。" },
            { kTooltipAbSlotA,        "点击：加载槽 A。右键：保存当前状态。" },
            { kTooltipAbSlotB,        "点击：加载槽 B。右键：保存当前状态。" },
            { kTooltipAutoScroll,     "播放时自动滚动编辑器视图" },
            { kTooltipPresetGallery,  "打开预设画廊" },
            { kTooltipUndo,           "撤销（Ctrl+Z）" },
            { kTooltipRedo,           "重做（Ctrl+Y）" },
            { kLabelUndo,             "撤销" },
            { kLabelRedo,             "重做" },
            { kTooltipPluginPreset,      "插件预设" },
            { kTooltipPluginPresetPrev,  "上一个预设" },
            { kTooltipPluginPresetNext,  "下一个预设" },
            { kTooltipPluginPresetSave,  "保存插件预设" },
            { kButtonPianoRoll,       "钢琴卷帘" },
            { kTooltipPianoRoll,      "切换钢琴卷帘编辑方式（音符吸附到键盘行）" },
            { kTooltipCurveOptions,   "曲线编辑器选项" },
            { kTooltipPlay,           "播放（启动独立运行时间线）" },
            { kTooltipStop,           "停止（冻结独立运行时间线以便编辑）" },
            { kTooltipRewind,         "倒回（重置播放指针）" },
            { kLegendInput,           "输入" },
            { kLegendOutput,          "输出" },
            { kLegendHarmony,         "和声" },
            { kLegendScrollHint,      "滚轮：滚动" },
            { kLegendZoomHint,        "Ctrl+滚轮：缩放" },
            { kLegendInTune,          "准音" },
            { kStatusChecking,        "检查中..." },
            { kStatusUpdateAvailable, "有更新可用" },
            { kStatusUpToDate,        "已是最新" },
            { kStatusUpdateFailed,    "更新检查失败" },
            { kStatusUpdatePrefix,    "更新 " },
            { kHelpTitle,             "键盘快捷键和鼠标控制" },
            { kHelpCloseHint,         "点击任意位置关闭" },
            { kHelpMouseWheel,        "垂直滚动（音高）" },
            { kHelpCtrlWheel,         "放大/缩小" },
            { kHelpClickDrag,         "移动曲线点" },
            { kHelpDoubleClick,       "添加新曲线点" },
            { kHelpRightClick,        "删除曲线点" },
            { kHelpCopy,              "复制选中的点" },
            { kHelpPaste,             "粘贴复制的点" },
            { kHelpDelete,            "删除选中的点" },
            { kHelpUndo,              "撤销" },
            { kHelpRedo,              "重做" },
            { kHelpToggleHelp,        "切换此帮助覆盖层" },
            { kHelpScope,             "快捷键仅在曲线编辑器获得焦点时生效" },
            { kDlgExport,             "导出" },
            { kDlgExportPng,          "将当前视图导出为 PNG" },
            { kDlgExportNotFound,     "找不到要导出的组件。" },
            { kDlgImageSaved,         "图片已保存到：\n" },
            { kDlgImageFailed,        "保存图片失败。" },
            { kDlgSavePreset,         "保存预设" },
            { kDlgSavePresetDesc,     "将当前曲线编辑器配置保存为自定义预设。" },
            { kDlgSavePluginPreset,    "保存插件预设" },
            { kDlgSavePluginPresetDesc, "将当前插件配置保存为自定义预设。" },
            { kDlgSave,               "保存" },
            { kDlgInvalidName,        "名称无效" },
            { kDlgEmptyName,          "预设名称不能为空。" },
            { kDlgOverwrite,          "覆盖预设？" },
            { kDlgOverwriteDesc,      "已存在同名预设。\n是否覆盖？" },
            { kDlgOverwriteBtn,       "覆盖" },
            { kDlgPresetSaved,        "预设已保存" },
            { kDlgPresetSavedDesc,    "已保存自定义预设：\n" },
            { kDlgSaveFailed,         "保存失败" },
            { kDlgSaveFailedDesc,     "无法写入预设文件。" },
            { kDlgDeletePreset,       "删除预设？" },
            { kDlgDeletePresetDesc,   "永久删除此自定义预设？\n" },
            { kDlgDelete,             "删除" },
            { kDlgDeleteFailed,       "删除失败" },
            { kDlgDeleteFailedDesc,   "无法删除预设文件。请检查权限。" },
            { kDlgPresetDeleted,      "预设已删除" },
            { kDlgPresetDeletedDesc,  "已删除自定义预设：\n" },
            { kDlgMidiLearn,          "MIDI 学习" },
            { kDlgMidiLearnDesc,      "移动 MIDI 控制器以将其分配给此参数。\n按 Esc 取消。" },
            { kDlgOk,                 "确定" },
            { kDlgDelete_,            "删除" },
            { kMidiLearnSpeed,        "速度" },
            { kMidiLearnAmount,       "量" },
            { kMidiLearnFormant,      "共振峰" },
            { kMidiLearnLeadRoom,      "主唱房间" },
            { kMidiLearnLeadHall,      "主唱大厅" },
            { kMidiLearnHarmonyRoom,   "和声房间" },
            { kMidiLearnHarmonyHall,   "和声大厅" },
            { kMidiLearnReverbDucking, "混响闪避" },
            { kMidiLearnOutputTrim,   "输出微调" },
            { kMidiLearnFlexTune,     "灵活调音" },
            { kMidiLearnHumanize,     "人性化" },
            { kMidiLearnVibrato,       "颤音" },
            { kMidiLearnAttack,        "起音" },
            { kMidiLearnAttackRelease, "起音释放" },
            { kMidiLearnHarmonyGain,  "和声增益" },
            { kMidiLearnHarmonyBlend, "和声混合" },
            { kMidiLearnHarmonyTone,  "和声音色" },
            { kMidiLearnDelayMix,     "延迟混合" },
            { kFrameTitleCorrection,   "校正" },
            { kFrameTitleKeyScale,     "根音与音阶" },
            { kFrameTitleEffects,      "效果器" },
            { kFrameTitleReverb,       "混响" },
            { kFrameTitleHarmony,      "和声" },
            { kHintScrollZoom,        "鼠标滚轮：滚动 | " },
            { kHintZoom,              "+鼠标滚轮：缩放" },
            { kHintAddPoint,          "双击：添加点 | 右键：曲线预设" },
            { kHintLiveMode,          "实时模式：切换到曲线编辑器进行编辑" },
        };

        switch (lang)
        {
            case Language::English:  return english;
            case Language::French:   return french;
            case Language::German:   return german;
            case Language::Spanish:  return spanish;
            case Language::Japanese: return japanese;
            case Language::Chinese:  return chinese;
        }
        return english;
    }

    /** Translate a key to the current language. Falls back to English. */
    inline juce::String tr (const char* key)
    {
        // "Gate" is an audio-industry term kept untranslated in every language
        // (French "Porte" / Spanish "Puerta" are misleading); always show the
        // English label regardless of the active language.
        if (key == Keys::kLabelNoiseGate)
        {
            const auto& en = getTranslations (Language::English);
            auto enIt = en.find (Keys::kLabelNoiseGate);
            if (enIt != en.end()) return juce::String (juce::CharPointer_UTF8 (enIt->second));
        }
        const auto& map = getTranslations (currentLanguage());
        auto it = map.find (key);
        // Explicit UTF-8 conversion: without CharPointer_UTF8, juce::String(const char*)
        // only accepts ASCII and asserts (Debug) on characters > 127
        // (French, German, Spanish accents, and especially multi-byte Japanese).
        if (it != map.end()) return juce::String (juce::CharPointer_UTF8 (it->second));
        // Fallback to English
        const auto& en = getTranslations (Language::English);
        auto enIt = en.find (key);
        if (enIt != en.end()) return juce::String (juce::CharPointer_UTF8 (enIt->second));
        return key;
    }

    /** Native display name of a language, for the UI language menu.
        Each language is shown under its own name (English, Francais, Deutsch,
        Espanol, Japanese, Chinese). The literals are wrapped in CharPointer_UTF8
        and live in this (UTF-8) translation file so they render correctly even
        when the calling TU is not saved as UTF-8. */
    inline juce::String languageDisplayName (Language lang)
    {
        switch (lang)
        {
            case Language::English:  return juce::String (juce::CharPointer_UTF8 ("English"));
            case Language::French:   return juce::String (juce::CharPointer_UTF8 ("Francais"));
            case Language::German:   return juce::String (juce::CharPointer_UTF8 ("Deutsch"));
            case Language::Spanish:  return juce::String (juce::CharPointer_UTF8 ("Espanol"));
            case Language::Japanese: return juce::String (juce::CharPointer_UTF8 ("\u65e5\u672c\u8a9e"));
            case Language::Chinese:  return juce::String (juce::CharPointer_UTF8 ("\u4e2d\u6587"));
        }
        return juce::String (juce::CharPointer_UTF8 ("English"));
    }
}



