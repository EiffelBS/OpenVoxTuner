#pragma once
// VoiceTypeModeLayoutTest.cpp
// Unit test
// Copyright (C) 2026 EiffelBS. Licensed under AGPLv3.
//
// The advanced correction row used to put Voice Type alone in a kVoiceComboW column. A mode selector added
// a second column measured from the localised names (modeColumnNeed()), and the detected-register badge got
// a strip of its own spanning what is left. JUCE gives a combo's text width - 30 px
// (ebs::LookAndFeel::positionComboBoxText), so this guard measures what each shipped locale needs against
// those rooms: a rename that no longer fits fails here instead of clipping on screen, exactly as
// EffectsCellLayoutTest does for the Effects cells.

#include <juce_audio_processors/juce_audio_processors.h>
#include <iostream>

#include "../../Source/ui/OVTLanguages.h"
#include "../../Source/ui/OVTFonts.h"

class VoiceTypeModeLayoutTest : public juce::UnitTest
{
public:
    VoiceTypeModeLayoutTest() : juce::UnitTest ("VoiceTypeModeLayout") {}

    void runTest() override
    {
        const auto savedLanguage = ovt::currentLanguage();

        // Kept in step with PluginEditor.h and modeColumnNeed() by hand, the same way EffectsCellLayoutTest
        // keeps the cell floor: these are the ROOMS the layout promises, so moving a constant is a decision
        // that has to be re-made here too.
        constexpr int voiceComboW   = 130;  // kVoiceComboW, the Voice Type column
        constexpr int modeFloor     = 58;   // modeColumnNeed()'s floor for a compact locale
        constexpr int modePadding   = 40;   // glyph margin + text room beyond the widest mode name
        constexpr int comboTextRoom = 30;   // a combo leaves width - 30 for its label
        constexpr int kAdvancedW    = 160;  // kAdvancedW, the room the rows needed before a mode existed

        const ovt::Language shipped[] = { ovt::Language::English, ovt::Language::French,
                                          ovt::Language::German,  ovt::Language::Spanish,
                                          ovt::Language::Japanese, ovt::Language::Chinese };

        beginTest ("the register names fit the Voice Type column's text room, in every locale");

        const char* const registerKeys[] = {
            ovt::Keys::kVoiceTypeUniversal, ovt::Keys::kVoiceTypeBass, ovt::Keys::kVoiceTypeBaritone,
            ovt::Keys::kVoiceTypeTenor,     ovt::Keys::kVoiceTypeAlto, ovt::Keys::kVoiceTypeSoprano
        };

        int widestOverall = 0;

        for (const auto language : shipped)
        {
            ovt::currentLanguage() = language;

            int widest = 0;
            juce::String widestText;
            for (int i = 0; i < 6; ++i)
            {
                const auto text = ovt::tr (registerKeys[i]);
                const int w = static_cast<int> (std::ceil (
                    juce::GlyphArrangement::getStringWidth (ebs::fontComboBox(), text)));
                if (w > widest) { widest = w; widestText = text; }
            }

            widestOverall = juce::jmax (widestOverall, widest);
            std::cout << "       voice type: " << ovt::languageDisplayName (language)
                      << " longest register \"" << widestText << "\" " << widest
                      << " px in a " << voiceComboW - comboTextRoom << " px text room\n";

            expectLessOrEqual (widest, voiceComboW - comboTextRoom,
                                "the longest register name fits the Voice Type column's text room");
        }

        beginTest ("the detected badge reads inside the room the two columns leave in the open zone");

        for (const auto language : shipped)
        {
            ovt::currentLanguage() = language;

            // The badge line is built from the format key with each register name substituted, at the legend font
            // the label uses. Its row spans the WHOLE open zone (the widest string this block writes), so its room
            // is that zone's measured width less the small margin a centred-left JUCE label keeps.
            int widestMode = 0;
            const char* const modeKeys[] = { ovt::Keys::kVoiceTypeModeOff, ovt::Keys::kVoiceTypeModeSuggest,
                                             ovt::Keys::kVoiceTypeModeAuto };
            for (const auto key : modeKeys)
                widestMode = juce::jmax (widestMode, static_cast<int> (std::ceil (
                    juce::GlyphArrangement::getStringWidth (ebs::fontComboBox(), ovt::tr (key)))));

            const int openW     = kAdvancedW + juce::jmax (modeFloor, widestMode + modePadding);
            const int badgeRoom = openW - 4;   // centred-left label keeps a few px of margin on both edges

            int widestBadge = 0;
            for (int i = 1; i < 6; ++i) // the badge never names Universal: it names a register
            {
                const auto line = juce::String::formatted (ovt::tr (ovt::Keys::kVoiceTypeDetectedFormat),
                                                           ovt::tr (registerKeys[i]).getCharPointer());
                widestBadge = juce::jmax (widestBadge, static_cast<int> (std::ceil (
                    juce::GlyphArrangement::getStringWidth (ovt::fontLegendHint(), line))));
            }

            std::cout << "       badge: " << ovt::languageDisplayName (language)
                      << " widest detected line " << widestBadge << " px, strip room " << badgeRoom << " px\n";

            expectLessOrEqual (widestBadge, badgeRoom,
                               "the detected-register badge reads inside the strip its row leaves it");
        }

        ovt::currentLanguage() = savedLanguage;
    }
};

static VoiceTypeModeLayoutTest voiceTypeModeLayoutTest;
