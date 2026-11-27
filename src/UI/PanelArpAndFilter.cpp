/*
* Copyright 2017 Xavier Hosxe
*
* Author: Xavier Hosxe (xavier <dot> hosxe
*                      (at) g m a i l <dot> com)
*
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
* GNU General Public License for more details.
* You should have received a copy of the GNU General Public License
* along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "JuceHeader.h"
#include "SliderPfm2.h"
#include "../Pfm2Parameter.h"
#include "../ListProperty.h"


#include "PanelArpAndFilter.h"




struct NameAndId effectNameInit[] = { { "Off",	1, 0 },
    { "Mix simple mixer",	2, 0 },
    { "LP low pass",	3, 0 },
    { "HP high pass",	4, 0 },
    { "Bass",	5, 0 },
    { "BP band pass",	6, 0 },
    { "Crush ",	7, 0 },
    { "LP2 Low pass flavour 2",	8, 0 },
    { "HP2 High pass flavour 2",	9, 0 },
    { "BP2 Band pass flavour 2",	10, 0 },
    { "Lp3 state variable Low pass",	11, 0 },
    { "Hp3 state variable High pass",	12, 0 },
    { "Bp3 state variable band pass",	13, 0 },
    { "Peak state variable peak",	14, 0 },
    { "Notc state variable notchmode",	15, 0 },
    { "Bell state variable EQ",	16, 0 },
    { "LowS state variable low shelf",	17, 0 },
    { "HigS state variable high shelf",	18, 0 },
    { "LpHp Distortion from LP to HP",	19, 0 },
    { "BpDs saturated band pass",	20, 0 },
    { "LPws distorted low pass and presence",	21, 0 },
    { "Tilt frequency emphasis",	22, 0 },
    { "Pann stereo placement tool",	23, 0 },
    { "Sat guitare saturation",	24, 0 },
    { "Sigm tanh waveshaper saturation",	25, 0 },
    { "Fold amplifier and folder",	26, 0 },
    { "Wrap amplifier and wrapper",	27, 0 },
    { "Rot rotation in the stereo field",	28, 0 },
    { "Txr1 bitmangling texture 1",	29, 0 },
    { "Txr2 bitmangling texture 2",	30, 0 },
    { "LPx1 xor low pass + fold",	31, 0 },
    { "LPx2 xor low pass + fold",	32, 0 },
    { "LpSn saturated low pass",	33, 0 },
    { "HpSn saturated high pass",	34, 0 },
    { "Not4 quad notch filter",	35, 0 },
    { "Ap4 all pass quad filter",	36, 0 },
    { "Ap4b resonant all pass quad filter",	37, 0 },
    { "Ap4D diffusion all pass quad filter",	38, 0 },
    { "Oryx 2 peaks format",	39, 0 },
    { "Orx2 3 peaks formant",	40, 0 },
    { "Orx3 3 peaks format and distortion",	41, 0 },
    { "18db 3 pole soft low pass",	42, 0 },
    { "La+d ladder 1",	43, 0 },
    { "Lad+ ladder 2",	44, 0 },
    { "Diod ladder 3",	45, 0 },
    { "L+d+ ladder 4",	46, 0 },
    { "h3o+ tb303 filter",	47, 0 },
    { "Svh3 svf with hp in feedback loop",	48, 0 },
    { "Alkx double sample rate reduction",	49, 0 },
    { "", 50, 0 }
};



//==============================================================================
PanelArpAndFilter::PanelArpAndFilter ()
{

    ListProperty filterList("filters", ".filters.xml");
    filterList.init(effectNameInit);
    NameAndId* fxNames = filterList.getList();


    arpGroupComponent_.reset (new GroupComponent ("Arp group",
                                                 TRANS("Arpeggiator")));
    addAndMakeVisible (arpGroupComponent_.get());
    arpGroupComponent_->setTextLabelPosition (Justification::centredLeft);
    arpGroupComponent_->setColour (GroupComponent::outlineColourId, Colours::cadetblue);
    arpGroupComponent_->setColour (GroupComponent::textColourId, Colours::cadetblue);

    arpBPM_.reset (new Slider ("Arp bpm"));
    addAndMakeVisible (arpBPM_.get());
    arpBPM_->setRange (10, 240, 1);
    arpBPM_->setSliderStyle (Slider::RotaryVerticalDrag);
    arpBPM_->setTextBoxStyle (Slider::TextBoxBelow, false, 40, 20);
    arpBPM_->addListener (this);

    arpBPMLabel_.reset (new Label ("arp bpm label",
                                  TRANS("BPM")));
    addAndMakeVisible (arpBPMLabel_.get());
    arpBPMLabel_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    arpBPMLabel_->setJustificationType (Justification::centredTop);
    arpBPMLabel_->setEditable (false, false, false);
    arpBPMLabel_->setColour (TextEditor::textColourId, Colours::black);
    arpBPMLabel_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    arpDirectionLabel_.reset (new Label ("arp direction label",
                                        TRANS("Direction")));
    addAndMakeVisible (arpDirectionLabel_.get());
    arpDirectionLabel_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    arpDirectionLabel_->setJustificationType (Justification::centredTop);
    arpDirectionLabel_->setEditable (false, false, false);
    arpDirectionLabel_->setColour (TextEditor::textColourId, Colours::black);
    arpDirectionLabel_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    arpOctaveLabel_.reset (new Label ("arp octave label",
                                     TRANS("Octave")));
    addAndMakeVisible (arpOctaveLabel_.get());
    arpOctaveLabel_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    arpOctaveLabel_->setJustificationType (Justification::centredTop);
    arpOctaveLabel_->setEditable (false, false, false);
    arpOctaveLabel_->setColour (TextEditor::textColourId, Colours::black);
    arpOctaveLabel_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    arpPatternLabel_.reset (new Label ("arp pattern label",
                                      TRANS("Pattern")));
    addAndMakeVisible (arpPatternLabel_.get());
    arpPatternLabel_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    arpPatternLabel_->setJustificationType (Justification::centredTop);
    arpPatternLabel_->setEditable (false, false, false);
    arpPatternLabel_->setColour (TextEditor::textColourId, Colours::black);
    arpPatternLabel_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    arpDivisionLabel_.reset (new Label ("arp division label",
                                       TRANS("Division")));
    addAndMakeVisible (arpDivisionLabel_.get());
    arpDivisionLabel_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    arpDivisionLabel_->setJustificationType (Justification::centredTop);
    arpDivisionLabel_->setEditable (false, false, false);
    arpDivisionLabel_->setColour (TextEditor::textColourId, Colours::black);
    arpDivisionLabel_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    arpDurationLabel_.reset (new Label ("arp Duration label",
                                       TRANS("Duration")));
    addAndMakeVisible (arpDurationLabel_.get());
    arpDurationLabel_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    arpDurationLabel_->setJustificationType (Justification::centredTop);
    arpDurationLabel_->setEditable (false, false, false);
    arpDurationLabel_->setColour (TextEditor::textColourId, Colours::black);
    arpDurationLabel_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    arpLatchLabel_.reset (new Label ("arp Latch label",
                                    TRANS("Latch")));
    addAndMakeVisible (arpLatchLabel_.get());
    arpLatchLabel_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    arpLatchLabel_->setJustificationType (Justification::centredTop);
    arpLatchLabel_->setEditable (false, false, false);
    arpLatchLabel_->setColour (TextEditor::textColourId, Colours::black);
    arpLatchLabel_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    arpDirectionCombo_.reset (new ComboBox ("Arp direction"));
    addAndMakeVisible (arpDirectionCombo_.get());
    arpDirectionCombo_->setEditableText (false);
    arpDirectionCombo_->setJustificationType (Justification::centredLeft);
    arpDirectionCombo_->setTextWhenNothingSelected (String());
    arpDirectionCombo_->setTextWhenNoChoicesAvailable (TRANS("(no choices)"));
    arpDirectionCombo_->addItem (TRANS("Up"), 1);
    arpDirectionCombo_->addItem (TRANS("Down"), 2);
    arpDirectionCombo_->addItem (TRANS("Up & Down"), 3);
    arpDirectionCombo_->addItem (TRANS("As played"), 4);
    arpDirectionCombo_->addItem (TRANS("Random"), 5);
    arpDirectionCombo_->addItem (TRANS("Chord"), 6);
    arpDirectionCombo_->addItem (TRANS("Rotate Up"), 7);
    arpDirectionCombo_->addItem (TRANS("Rotate Down"), 8);
    arpDirectionCombo_->addItem (TRANS("Rotate U&D"), 9);
    arpDirectionCombo_->addItem (TRANS("Shift Up"), 10);
    arpDirectionCombo_->addItem (TRANS("Shift Down"), 11);
    arpDirectionCombo_->addItem (TRANS("Shift U&D"), 12);
    arpDirectionCombo_->addSeparator();
    arpDirectionCombo_->addListener (this);

    arpOctavleSlider_.reset (new Slider ("Arp octave"));
    addAndMakeVisible (arpOctavleSlider_.get());
    arpOctavleSlider_->setRange (1, 3, 1);
    arpOctavleSlider_->setSliderStyle (Slider::RotaryVerticalDrag);
    arpOctavleSlider_->setTextBoxStyle (Slider::TextBoxBelow, false, 40, 20);
    arpOctavleSlider_->addListener (this);

    arpPatternCombo_.reset (new ComboBox ("Arp pattern"));
    addAndMakeVisible (arpPatternCombo_.get());
    arpPatternCombo_->setEditableText (false);
    arpPatternCombo_->setJustificationType (Justification::centredLeft);
    arpPatternCombo_->setTextWhenNothingSelected (String());
    arpPatternCombo_->setTextWhenNoChoicesAvailable (TRANS("(no choices)"));
    arpPatternCombo_->addItem (TRANS("1"), 1);
    arpPatternCombo_->addItem (TRANS("2"), 2);
    arpPatternCombo_->addItem (TRANS("3"), 3);
    arpPatternCombo_->addItem (TRANS("4"), 4);
    arpPatternCombo_->addItem (TRANS("5"), 5);
    arpPatternCombo_->addItem (TRANS("6"), 6);
    arpPatternCombo_->addItem (TRANS("7"), 7);
    arpPatternCombo_->addItem (TRANS("8"), 8);
    arpPatternCombo_->addItem (TRANS("9"), 9);
    arpPatternCombo_->addItem (TRANS("10"), 10);
    arpPatternCombo_->addItem (TRANS("11"), 11);
    arpPatternCombo_->addItem (TRANS("12"), 12);
    arpPatternCombo_->addItem (TRANS("13"), 13);
    arpPatternCombo_->addItem (TRANS("14"), 14);
    arpPatternCombo_->addItem (TRANS("15"), 15);
    arpPatternCombo_->addItem (TRANS("16"), 16);
    arpPatternCombo_->addItem (TRANS("17"), 17);
    arpPatternCombo_->addItem (TRANS("18"), 18);
    arpPatternCombo_->addItem (TRANS("19"), 19);
    arpPatternCombo_->addItem (TRANS("20"), 20);
    arpPatternCombo_->addItem (TRANS("21"), 21);
    arpPatternCombo_->addItem (TRANS("22"), 22);
    arpPatternCombo_->addItem (TRANS("User 1"), 23);
    arpPatternCombo_->addItem (TRANS("User 2"), 24);
    arpPatternCombo_->addItem (TRANS("User 3"), 25);
    arpPatternCombo_->addItem (TRANS("User 4"), 26);
    arpPatternCombo_->addSeparator();
    arpPatternCombo_->addListener (this);

    arpDivisionCombo_.reset (new ComboBox ("Arp division"));
    addAndMakeVisible (arpDivisionCombo_.get());
    arpDivisionCombo_->setEditableText (false);
    arpDivisionCombo_->setJustificationType (Justification::centredLeft);
    arpDivisionCombo_->setTextWhenNothingSelected (String());
    arpDivisionCombo_->setTextWhenNoChoicesAvailable (TRANS("(no choices)"));
    arpDivisionCombo_->addItem (TRANS("2/1"), 1);
    arpDivisionCombo_->addItem (TRANS("3/2"), 2);
    arpDivisionCombo_->addItem (TRANS("1/1"), 3);
    arpDivisionCombo_->addItem (TRANS("3/4"), 4);
    arpDivisionCombo_->addItem (TRANS("2/3"), 5);
    arpDivisionCombo_->addItem (TRANS("1/2"), 6);
    arpDivisionCombo_->addItem (TRANS("3/8"), 7);
    arpDivisionCombo_->addItem (TRANS("1/3"), 8);
    arpDivisionCombo_->addItem (TRANS("1/4"), 9);
    arpDivisionCombo_->addItem (TRANS("1/6"), 10);
    arpDivisionCombo_->addItem (TRANS("1/8"), 11);
    arpDivisionCombo_->addItem (TRANS("1/12"), 12);
    arpDivisionCombo_->addItem (TRANS("1/16"), 13);
    arpDivisionCombo_->addItem (TRANS("1/24"), 14);
    arpDivisionCombo_->addItem (TRANS("1/32"), 15);
    arpDivisionCombo_->addItem (TRANS("1/48"), 16);
    arpDivisionCombo_->addItem (TRANS("1/96"), 17);
    arpDivisionCombo_->addListener (this);

    arpDurationCombo_.reset (new ComboBox ("Arp duration"));
    addAndMakeVisible (arpDurationCombo_.get());
    arpDurationCombo_->setEditableText (false);
    arpDurationCombo_->setJustificationType (Justification::centredLeft);
    arpDurationCombo_->setTextWhenNothingSelected (String());
    arpDurationCombo_->setTextWhenNoChoicesAvailable (TRANS("(no choices)"));
    arpDurationCombo_->addItem (TRANS("2/1"), 1);
    arpDurationCombo_->addItem (TRANS("3/2"), 2);
    arpDurationCombo_->addItem (TRANS("1/1"), 3);
    arpDurationCombo_->addItem (TRANS("3/4"), 4);
    arpDurationCombo_->addItem (TRANS("2/3"), 5);
    arpDurationCombo_->addItem (TRANS("1/2"), 6);
    arpDurationCombo_->addItem (TRANS("3/8"), 7);
    arpDurationCombo_->addItem (TRANS("1/3"), 8);
    arpDurationCombo_->addItem (TRANS("1/4"), 9);
    arpDurationCombo_->addItem (TRANS("1/6"), 10);
    arpDurationCombo_->addItem (TRANS("1/8"), 11);
    arpDurationCombo_->addItem (TRANS("1/12"), 12);
    arpDurationCombo_->addItem (TRANS("1/16"), 13);
    arpDurationCombo_->addItem (TRANS("1/24"), 14);
    arpDurationCombo_->addItem (TRANS("1/32"), 15);
    arpDurationCombo_->addItem (TRANS("1/48"), 16);
    arpDurationCombo_->addItem (TRANS("1/96"), 17);
    arpDurationCombo_->addListener (this);

    arpLatchCombo_.reset (new ComboBox ("Arp latch"));
    addAndMakeVisible (arpLatchCombo_.get());
    arpLatchCombo_->setEditableText (false);
    arpLatchCombo_->setJustificationType (Justification::centredLeft);
    arpLatchCombo_->setTextWhenNothingSelected (String());
    arpLatchCombo_->setTextWhenNoChoicesAvailable (TRANS("(no choices)"));
    arpLatchCombo_->addItem (TRANS("Off"), 1);
    arpLatchCombo_->addItem (TRANS("On"), 2);
    arpLatchCombo_->addListener (this);

    filterGroupComponent_.reset (new GroupComponent ("Filter group",
                                                    TRANS("Filter")));
    addAndMakeVisible (filterGroupComponent_.get());
    filterGroupComponent_->setTextLabelPosition (Justification::centredLeft);
    filterGroupComponent_->setColour (GroupComponent::outlineColourId, Colour (0x00749fad));
    filterGroupComponent_->setColour (GroupComponent::textColourId, Colours::beige);

    filterParam1Label_.reset (new Label ("filter param1 label",
                                        TRANS("Param1")));
    addAndMakeVisible (filterParam1Label_.get());
    filterParam1Label_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    filterParam1Label_->setJustificationType (Justification::centredTop);
    filterParam1Label_->setEditable (false, false, false);
    filterParam1Label_->setColour (TextEditor::textColourId, Colours::black);
    filterParam1Label_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    filterParam1Slider_.reset (new Slider ("Filter param1"));
    addAndMakeVisible (filterParam1Slider_.get());
    filterParam1Slider_->setRange (0, 1, 0.01);
    filterParam1Slider_->setSliderStyle (Slider::RotaryVerticalDrag);
    filterParam1Slider_->setTextBoxStyle (Slider::TextBoxBelow, false, 40, 20);
    filterParam1Slider_->addListener (this);

    filterParam2Label_.reset (new Label ("filter param2 label",
                                        TRANS("Param2")));
    addAndMakeVisible (filterParam2Label_.get());
    filterParam2Label_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    filterParam2Label_->setJustificationType (Justification::centredTop);
    filterParam2Label_->setEditable (false, false, false);
    filterParam2Label_->setColour (TextEditor::textColourId, Colours::black);
    filterParam2Label_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    filterParam2Slider_.reset (new Slider ("Filter param2"));
    addAndMakeVisible (filterParam2Slider_.get());
    filterParam2Slider_->setRange (0, 1, 0.01);
    filterParam2Slider_->setSliderStyle (Slider::RotaryVerticalDrag);
    filterParam2Slider_->setTextBoxStyle (Slider::TextBoxBelow, false, 40, 20);
    filterParam2Slider_->addListener (this);

    filterGainLabel_.reset (new Label ("filter gain label",
                                      TRANS("Gain")));
    addAndMakeVisible (filterGainLabel_.get());
    filterGainLabel_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    filterGainLabel_->setJustificationType (Justification::centredTop);
    filterGainLabel_->setEditable (false, false, false);
    filterGainLabel_->setColour (TextEditor::textColourId, Colours::black);
    filterGainLabel_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    filterGainSlider_.reset (new Slider ("Filter gain"));
    addAndMakeVisible (filterGainSlider_.get());
    filterGainSlider_->setRange (0, 2, 0.01);
    filterGainSlider_->setSliderStyle (Slider::RotaryVerticalDrag);
    filterGainSlider_->setTextBoxStyle (Slider::TextBoxBelow, false, 40, 20);
    filterGainSlider_->addListener (this);

    arpClockComboBox_.reset (new ComboBox ("Arp clock"));
    addAndMakeVisible (arpClockComboBox_.get());
    arpClockComboBox_->setEditableText (false);
    arpClockComboBox_->setJustificationType (Justification::centredLeft);
    arpClockComboBox_->setTextWhenNothingSelected (TRANS("Off"));
    arpClockComboBox_->setTextWhenNoChoicesAvailable (TRANS("Off"));
    arpClockComboBox_->addItem (TRANS("Off"), 1);
    arpClockComboBox_->addItem (TRANS("Internal"), 2);
    arpClockComboBox_->addItem (TRANS("External"), 3);
    arpClockComboBox_->addSeparator();
    arpClockComboBox_->addListener (this);

    clockLabel_.reset (new Label ("clock label",
                                 TRANS("Clock:\n")));
    addAndMakeVisible (clockLabel_.get());
    clockLabel_->setFont (Font (FontOptions (15.00f, Font::plain)).withTypefaceStyle ("Regular"));
    clockLabel_->setJustificationType (Justification::centredLeft);
    clockLabel_->setEditable (false, false, false);
    clockLabel_->setColour (TextEditor::textColourId, Colours::black);
    clockLabel_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));

    filterComboBox_.reset (new ComboBox ("Filter type"));
    addAndMakeVisible (filterComboBox_.get());
    filterComboBox_->setEditableText (false);
    filterComboBox_->setJustificationType (Justification::centredLeft);
    filterComboBox_->setTextWhenNothingSelected (TRANS("Off"));
    filterComboBox_->setTextWhenNoChoicesAvailable (TRANS("Off"));
    filterComboBox_->addListener (this);



    for (int n = 0; fxNames[n].name != ""; n++) {
        filterComboBox_->addItem(TRANS(fxNames[n].name), fxNames[n].id);
    }

    for (int n = 0; n < 2; n++) {
        noteGroupComponent_[n] = std::make_unique<GroupComponent>("Note group" + String(n + 1), TRANS("Note" + String(n + 1) + " Scaling"));
        addAndMakeVisible(*noteGroupComponent_[n]);
        noteGroupComponent_[n]->setColour(GroupComponent::textColourId, Colour(0xff749FAD));
        noteGroupComponent_[n]->setColour(GroupComponent::outlineColourId, Colour(0xff749FAD));
        noteGroupComponent_[n]->setTextLabelPosition(Justification::centredLeft);

        noteBeforeLabel_[n] = std::make_unique<Label>("Note" + String(n + 1) + " before label ", "Before");
        addAndMakeVisible(*noteBeforeLabel_[n]);
        noteBeforeLabel_[n]->setJustificationType(Justification::centredTop);
        noteBefore_[n] = std::make_unique<ComboBox>("Note" + String(n + 1) + " before");
        addAndMakeVisible(*noteBefore_[n]);
        noteBefore_[n]->setEditableText(false);
        noteBefore_[n]->setJustificationType(Justification::centred);
        noteBefore_[n]->setColour(ComboBox::buttonColourId, Colours::blue);
        noteBefore_[n]->addItem("Flat", 1);
        noteBefore_[n]->addItem("+Linear", 2);
        noteBefore_[n]->addItem("+Linear*8", 3);
        noteBefore_[n]->addItem("+Exp", 4);
        noteBefore_[n]->addItem("-Linear", 5);
        noteBefore_[n]->addItem("-Linear*8", 6);
        noteBefore_[n]->addItem("-Exp", 7);
        noteBefore_[n]->setSelectedId(5);
        noteBefore_[n]->setScrollWheelEnabled(true);
        noteBefore_[n]->addListener(this);

        noteBreakLabel_[n] = std::make_unique<Label>("Note" + String(n + 1) + " break label ", "Break note");
        addAndMakeVisible(*noteBreakLabel_[n]);
        noteBreakLabel_[n]->setJustificationType(Justification::centredTop);
        noteBreak_[n] = std::make_unique<SliderPfm2>("Note" + String(n + 1) + " break");
        addAndMakeVisible(*noteBreak_[n]);
        noteBreak_[n]->setRange(0, 127.0f, 1.0f);
        noteBreak_[n]->setSliderStyle(Slider::RotaryVerticalDrag);
        noteBreak_[n]->setTextBoxStyle(Slider::TextBoxBelow, false, 35, 16);
        noteBreak_[n]->setDoubleClickReturnValue(true, 60.0f);
        noteBreak_[n]->setValue(60.0f, dontSendNotification);
        noteBreak_[n]->addListener(this);

        noteAfterLabel_[n] = std::make_unique<Label>("Note" + String(n + 1) + " after label ", "After");
        addAndMakeVisible(*noteAfterLabel_[n]);
        noteAfterLabel_[n]->setJustificationType(Justification::centred);
        noteAfter_[n] = std::make_unique<ComboBox>("Note" + String(n + 1) + " after");
        addAndMakeVisible(*noteAfter_[n]);
        noteAfter_[n]->setEditableText(false);
        noteAfter_[n]->setJustificationType(Justification::left);
        noteAfter_[n]->setColour(ComboBox::buttonColourId, Colours::blue);
        noteAfter_[n]->addItem("Flat", 1);
        noteAfter_[n]->addItem("+Linear", 2);
        noteAfter_[n]->addItem("+Linear*8", 3);
        noteAfter_[n]->addItem("+Exp", 4);
        noteAfter_[n]->addItem("-Linear", 5);
        noteAfter_[n]->addItem("-Linear*8", 6);
        noteAfter_[n]->addItem("-Exp", 7);
        noteAfter_[n]->setSelectedId(1);
        noteAfter_[n]->setScrollWheelEnabled(true);
        noteAfter_[n]->addListener(this);
    }

    arpDirectionCombo_->setScrollWheelEnabled(true);
    arpPatternCombo_->setScrollWheelEnabled(true);
    arpDivisionCombo_->setScrollWheelEnabled(true);
    arpDurationCombo_->setScrollWheelEnabled(true);
    arpLatchCombo_->setScrollWheelEnabled(true);
    arpClockComboBox_->setScrollWheelEnabled(true);

    filterComboBox_->setScrollWheelEnabled(true);

    setSize (900, 700);


	eventsToAdd_ = nullptr;

	arpClockComboBox_->setSelectedId(1);
	filterComboBox_->setSelectedId(1);

	arpDirectionCombo_->setSelectedId(1);
	arpPatternCombo_->setSelectedId(1);
	arpDivisionCombo_->setSelectedId(1);
	arpDurationCombo_->setSelectedId(1);
	arpLatchCombo_->setSelectedId(1);

	arpDirectionCombo_->setColour(ComboBox::buttonColourId, Colours::blue);
	arpPatternCombo_->setColour(ComboBox::buttonColourId, Colours::blue);
	arpDivisionCombo_->setColour(ComboBox::buttonColourId, Colours::blue);
	arpDurationCombo_->setColour(ComboBox::buttonColourId, Colours::blue);
	arpLatchCombo_->setColour(ComboBox::buttonColourId, Colours::blue);



}

PanelArpAndFilter::~PanelArpAndFilter()
{

    arpGroupComponent_ = nullptr;
    arpBPM_ = nullptr;
    arpBPMLabel_ = nullptr;
    arpDirectionLabel_ = nullptr;
    arpOctaveLabel_ = nullptr;
    arpPatternLabel_ = nullptr;
    arpDivisionLabel_ = nullptr;
    arpDurationLabel_ = nullptr;
    arpLatchLabel_ = nullptr;
    arpDirectionCombo_ = nullptr;
    arpOctavleSlider_ = nullptr;
    arpPatternCombo_ = nullptr;
    arpDivisionCombo_ = nullptr;
    arpDurationCombo_ = nullptr;
    arpLatchCombo_ = nullptr;
    filterGroupComponent_ = nullptr;
    filterParam1Label_ = nullptr;
    filterParam1Slider_ = nullptr;
    filterParam2Label_ = nullptr;
    filterParam2Slider_ = nullptr;
    filterGainLabel_ = nullptr;
    filterGainSlider_ = nullptr;
    arpClockComboBox_ = nullptr;
    clockLabel_ = nullptr;
    filterComboBox_ = nullptr;


}

//==============================================================================
void PanelArpAndFilter::paint (Graphics& g)
{

    {
        float x = static_cast<float> (proportionOfWidth (0.0964f)), y = static_cast<float> (proportionOfHeight (0.3616f)), width = static_cast<float> (proportionOfWidth (0.8132f)), height = static_cast<float> (proportionOfHeight (0.2137f));
        Colour fillColour = Colour (0x8fa52a2a);
        Colour strokeColour = Colours::cadetblue;
        g.setColour (fillColour);
        g.fillRoundedRectangle (x, y, width, height, 10.000f);
        g.setColour (strokeColour);
        g.drawRoundedRectangle (x, y, width, height, 10.000f, 2.000f);
    }
}

void PanelArpAndFilter::resized()
{

    arpGroupComponent_->setBounds (proportionOfWidth (0.0169f), proportionOfHeight (0.0254f), proportionOfWidth (0.9630f), proportionOfHeight (0.3043f));
    arpBPM_->setBounds (proportionOfWidth (0.1521f), proportionOfHeight (0.1141f), proportionOfWidth (0.1373f), proportionOfHeight (0.1759f));
    arpBPMLabel_->setBounds (proportionOfWidth (0.1774f), proportionOfHeight (0.0761f), proportionOfWidth (0.0908f), 20);
    arpDirectionLabel_->setBounds (proportionOfWidth (0.4393f), proportionOfHeight (0.0887f), proportionOfWidth (0.0908f), 20);
    arpOctaveLabel_->setBounds (proportionOfWidth (0.2978f), proportionOfHeight (0.1014f), proportionOfWidth (0.0908f), 20);
    arpPatternLabel_->setBounds (proportionOfWidth (0.5913f), proportionOfHeight (0.0887f), proportionOfWidth (0.0908f), 20);
    arpDivisionLabel_->setBounds (proportionOfWidth (0.4393f), proportionOfHeight (0.2029f), proportionOfWidth (0.0908f), 20);
    arpDurationLabel_->setBounds (proportionOfWidth (0.5913f), proportionOfHeight (0.2029f), proportionOfWidth (0.0908f), 20);
    arpLatchLabel_->setBounds (proportionOfWidth (0.8110f), proportionOfHeight (0.1521f), proportionOfWidth (0.0908f), 20);
    arpDirectionCombo_->setBounds (proportionOfWidth (0.4393f), proportionOfHeight (0.1268f), proportionOfWidth (0.0908f), 20);
    arpOctavleSlider_->setBounds (proportionOfWidth (0.2978f), proportionOfHeight (0.1411f), proportionOfWidth (0.0908f), proportionOfHeight (0.1220f));
    arpPatternCombo_->setBounds (proportionOfWidth (0.5913f), proportionOfHeight (0.1268f), proportionOfWidth (0.0908f), 20);
    arpDivisionCombo_->setBounds (proportionOfWidth (0.4393f), proportionOfHeight (0.2409f), proportionOfWidth (0.0908f), 20);
    arpDurationCombo_->setBounds (proportionOfWidth (0.5913f), proportionOfHeight (0.2409f), proportionOfWidth (0.0908f), 20);
    arpLatchCombo_->setBounds (proportionOfWidth (0.8110f), proportionOfHeight (0.1902f), proportionOfWidth (0.0908f), 20);
    filterGroupComponent_->setBounds (proportionOfWidth (0.0908f), proportionOfHeight (0.3629f), proportionOfWidth (0.8184f), proportionOfHeight (0.2076f));
    filterParam1Label_->setBounds (proportionOfWidth (0.4551f), proportionOfHeight (0.3803f), proportionOfWidth (0.0908f), 20);
    filterParam1Slider_->setBounds (proportionOfWidth (0.4551f), proportionOfHeight (0.4152f), proportionOfWidth (0.0908f), proportionOfHeight (0.1220f));
    filterParam2Label_->setBounds (proportionOfWidth (0.5449f), proportionOfHeight (0.3772f), proportionOfWidth (0.0908f), 20);
    filterParam2Slider_->setBounds (proportionOfWidth (0.5449f), proportionOfHeight (0.4168f), proportionOfWidth (0.0908f), proportionOfHeight (0.1220f));
    filterGainLabel_->setBounds (proportionOfWidth (0.7276f), proportionOfHeight (0.3772f), proportionOfWidth (0.0908f), 20);
    filterGainSlider_->setBounds (proportionOfWidth (0.7276f), proportionOfHeight (0.4152f), proportionOfWidth (0.0908f), proportionOfHeight (0.1220f));
    arpClockComboBox_->setBounds (proportionOfWidth (0.0338f), proportionOfHeight (0.1268f), proportionOfWidth (0.0908f), 20);
    clockLabel_->setBounds (proportionOfWidth (0.0507f), proportionOfHeight (0.0634f), 64, 24);
    filterComboBox_->setBounds (proportionOfWidth (0.1816f), proportionOfHeight (0.4517f), proportionOfWidth (0.1816f), 20);

	float h = 0.7f;
	for (int k = 0; k < 2; k++) {
		// 0.05 0.65 0.47 0.25
		noteGroupComponent_[k]->setBounds(proportionOfWidth(0.03f + .5f * k), proportionOfHeight(0.65f), proportionOfWidth(0.44f), proportionOfHeight(0.25f));

		noteBeforeLabel_[k]->setBounds(proportionOfWidth(0.08f + .5f * k), proportionOfHeight(h), proportionOfWidth(0.07f), 20);
		noteBefore_[k]->setBounds(proportionOfWidth(0.08f + .5f * k), proportionOfHeight(h + 0.05f), proportionOfWidth(0.07f), 20);

		noteBreakLabel_[k]->setBounds(proportionOfWidth(0.20f + .5f * k), proportionOfHeight(h), proportionOfWidth(0.09f), 20);
		noteBreak_[k]->setBounds(proportionOfWidth(0.20f + .5f * k), proportionOfHeight(h + 0.03f), proportionOfWidth(0.09f), proportionOfHeight(0.12f));

		noteAfterLabel_[k]->setBounds(proportionOfWidth(0.34f + .5f * k), proportionOfHeight(h), proportionOfWidth(0.07f), 20);
		noteAfter_[k]->setBounds(proportionOfWidth(0.34f + .5f * k), proportionOfHeight(h + 0.05f), proportionOfWidth(0.07f), 20);
	}
}

void PanelArpAndFilter::sliderValueChanged (Slider* sliderThatWasMoved)
{
	sliderValueChanged(sliderThatWasMoved, true);

    if (sliderThatWasMoved == arpBPM_.get())
    {
    }
    else if (sliderThatWasMoved == arpOctavleSlider_.get())
    {
    }
    else if (sliderThatWasMoved == filterParam1Slider_.get())
    {
    }
    else if (sliderThatWasMoved == filterParam2Slider_.get())
    {
    }
    else if (sliderThatWasMoved == filterGainSlider_.get())
    {
    }

}

void PanelArpAndFilter::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{
	comboBoxChanged(comboBoxThatHasChanged, true);

    if (comboBoxThatHasChanged == arpDirectionCombo_.get())
    {
    }
    else if (comboBoxThatHasChanged == arpPatternCombo_.get())
    {
    }
    else if (comboBoxThatHasChanged == arpDivisionCombo_.get())
    {
    }
    else if (comboBoxThatHasChanged == arpDurationCombo_.get())
    {
    }
    else if (comboBoxThatHasChanged == arpLatchCombo_.get())
    {
    }
    else if (comboBoxThatHasChanged == arpClockComboBox_.get())
    {
    }
    else if (comboBoxThatHasChanged == filterComboBox_.get())
    {
    }

}






void PanelArpAndFilter::comboBoxChanged(ComboBox* comboBoxThatHasChanged, bool fromPluginUI) {
	// Update the value if the change comes from the UI
	if (fromPluginUI) {
		AudioProcessorParameter* parameterReady = parameterMap_[comboBoxThatHasChanged->getName()];
		if (parameterReady != nullptr) {
			float value = (float)comboBoxThatHasChanged->getSelectedId();
			((Pfm2Parameter*)parameterReady)->setRealValue(value);
		}
	}

    if (comboBoxThatHasChanged == arpClockComboBox_.get()) {
		if (arpClockComboBox_->getSelectedId() == 1) {
			arpIsNow(false, false);
		}
		else if (arpClockComboBox_->getSelectedId() == 2) {
			arpIsNow(true, true);
		}
		else if (arpClockComboBox_->getSelectedId() == 3) {
			arpIsNow(true, false);
		}
	}
	else if (comboBoxThatHasChanged == filterComboBox_.get()) {
		if (filterComboBox_->getSelectedId() == 1) {
			filterIsNow(false, false);
		}
		else if (filterComboBox_->getSelectedId() == 2) {
			filterIsNow(true, false);
		}
		else {
			filterIsNow(true, true);
		}
	}
}

void PanelArpAndFilter::sliderValueChanged(Slider* sliderThatWasMoved, bool fromPluginUI)
{
	// Update the value if the change comes from the UI
	if (fromPluginUI) {
		AudioProcessorParameter * parameterReady = parameterMap_[sliderThatWasMoved->getName()];
		if (parameterReady != nullptr) {
			float value = (float)sliderThatWasMoved->getValue();
			((Pfm2Parameter*)parameterReady)->setRealValue(value);
		}
	}
}

void PanelArpAndFilter::arpIsNow(bool arpOn, bool enableBPM) {
	arpBPM_->setEnabled(enableBPM);
	arpBPMLabel_->setEnabled(enableBPM);
	arpDirectionLabel_->setEnabled(arpOn);
	arpOctaveLabel_->setEnabled(arpOn);
	arpDivisionLabel_->setEnabled(arpOn);
	arpDurationLabel_->setEnabled(arpOn);
	arpLatchLabel_->setEnabled(arpOn);
	arpDirectionCombo_->setEnabled(arpOn);
	arpOctavleSlider_->setEnabled(arpOn);
	arpPatternCombo_->setEnabled(arpOn);
	arpDivisionCombo_->setEnabled(arpOn);
	arpDurationCombo_->setEnabled(arpOn);
	arpLatchCombo_->setEnabled(arpOn);
}

void PanelArpAndFilter::filterIsNow(bool paramOn1, bool paramOn2) {
	filterParam1Label_->setEnabled(paramOn1);
	filterParam1Slider_->setEnabled(paramOn1);
	filterParam2Label_->setEnabled(paramOn2);
	filterParam2Slider_->setEnabled(paramOn2);
}

void PanelArpAndFilter::buildParameters() {

	updateComboFromParameter(arpClockComboBox_.get());
	updateComboFromParameter(filterComboBox_.get());

	updateComboFromParameter(arpDirectionCombo_.get());
	updateComboFromParameter(arpPatternCombo_.get());
	updateComboFromParameter(arpDivisionCombo_.get());
	updateComboFromParameter(arpDurationCombo_.get());
	updateComboFromParameter(arpLatchCombo_.get());

	updateSliderFromParameter(arpBPM_.get());
	updateSliderFromParameter(arpOctavleSlider_.get());

	updateComboFromParameter(filterComboBox_.get());
	updateSliderFromParameter(filterParam1Slider_.get());
	updateSliderFromParameter(filterParam2Slider_.get());
	updateSliderFromParameter(filterGainSlider_.get());


	for (int k = 0; k < 2; k++) {
		updateComboFromParameter(noteBefore_[k].get());
		updateSliderFromParameter(noteBreak_[k].get());
		updateComboFromParameter(noteAfter_[k].get());
	}

}


void PanelArpAndFilter::updateComboFromParameter_hook(ComboBox* combo) {
	comboBoxChanged(combo, false);
}

void PanelArpAndFilter::updateSliderFromParameter_hook(Slider* slider) {
	sliderValueChanged(slider, false);
}

void PanelArpAndFilter::sliderDragStarted(Slider* slider) {
	AudioProcessorParameter * param = parameterMap_[slider->getName()];
	if (param != nullptr) {
		param->beginChangeGesture();
	}
}
void PanelArpAndFilter::sliderDragEnded(Slider* slider) {
	AudioProcessorParameter * param = parameterMap_[slider->getName()];
	if (param != nullptr) {
		param->endChangeGesture();
	}
}



//==============================================================================
#if 0
/*  -- Projucer information section --

    This is where the Projucer stores the metadata that describe this GUI layout, so
    make changes in here at your peril!

BEGIN_JUCER_METADATA

<JUCER_COMPONENT documentType="Component" className="PanelArpAndFilter" componentName=""
                 parentClasses="public Component, public PanelOfComponents" constructorParams=""
                 variableInitialisers="" snapPixels="8" snapActive="1" snapShown="1"
                 overlayOpacity="0.330" fixedSize="0" initialWidth="900" initialHeight="700">
  <BACKGROUND backgroundColour="0">
    <RECT pos="2 20% 4M 20%" fill="linear: 50 40%, 50 20%, 0=ff14576c, 1=ff083543"
          hasStroke="0"/>
    <RECT pos="2 39% 4M 21%" fill="linear: 50 40%, 50 60%, 0=ff14576c, 1=ff083543"
          hasStroke="0"/>
    <ROUNDRECT pos="9.636% 36.156% 81.316% 21.371%" cornerSize="10.0" fill="linear: 58.78% 35.659%, 71.233% 57.364%, 0=8fa52a2a, 1=b6a5462a"
               hasStroke="1" stroke="2, mitered, butt" strokeColour="solid: ff5f9ea0"/>
  </BACKGROUND>
  <GROUPCOMPONENT name="Arp group" id="13e5d1a66afb37f8" memberName="arpGroupComponent_"
                  virtualName="GroupComponent" explicitFocusOrder="0" pos="1.681% 2.519% 96.326% 30.426%"
                  outlinecol="ff5f9ea0" textcol="ff5f9ea0" title="Arpeggiator"
                  textpos="33"/>
  <SLIDER name="Arp bpm" id="834b58daf5daacae" memberName="arpBPM_" virtualName="Slider"
          explicitFocusOrder="0" pos="15.193% 11.434% 13.699% 17.636%"
          min="10.0" max="240.0" int="1.0" style="RotaryVerticalDrag" textBoxPos="TextBoxBelow"
          textBoxEditable="1" textBoxWidth="40" textBoxHeight="20" skewFactor="1.0"
          needsCallback="1"/>
  <LABEL name="arp bpm label" id="ae9087ef378fcc73" memberName="arpBPMLabel_"
         virtualName="" explicitFocusOrder="0" pos="17.746% 7.655% 9.091% 20"
         edTextCol="ff000000" edBkgCol="0" labelText="BPM" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="12"/>
  <LABEL name="arp direction label" id="dd08708728c535e1" memberName="arpDirectionLabel_"
         virtualName="" explicitFocusOrder="0" pos="43.898% 8.915% 9.091% 20"
         edTextCol="ff000000" edBkgCol="0" labelText="Direction" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="12"/>
  <LABEL name="arp octave label" id="a1efff324e6fc45a" memberName="arpOctaveLabel_"
         virtualName="" explicitFocusOrder="0" pos="29.763% 10.174% 9.091% 20"
         edTextCol="ff000000" edBkgCol="0" labelText="Octave" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="12"/>
  <LABEL name="arp pattern label" id="81abe99d3c3b9cb" memberName="arpPatternLabel_"
         virtualName="" explicitFocusOrder="0" pos="59.153% 8.915% 9.091% 20"
         edTextCol="ff000000" edBkgCol="0" labelText="Pattern" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="12"/>
  <LABEL name="arp division label" id="bc6d9b8d07143332" memberName="arpDivisionLabel_"
         virtualName="" explicitFocusOrder="0" pos="43.898% 20.252% 9.091% 20"
         edTextCol="ff000000" edBkgCol="0" labelText="Division" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="12"/>
  <LABEL name="arp Duration label" id="6e39565df396e160" memberName="arpDurationLabel_"
         virtualName="" explicitFocusOrder="0" pos="59.153% 20.252% 9.091% 20"
         edTextCol="ff000000" edBkgCol="0" labelText="Duration" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="12"/>
  <LABEL name="arp Latch label" id="4bba356716a40a00" memberName="arpLatchLabel_"
         virtualName="" explicitFocusOrder="0" pos="81.071% 15.213% 9.091% 20"
         edTextCol="ff000000" edBkgCol="0" labelText="Latch" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="12"/>
  <COMBOBOX name="Arp direction" id="5403f05ff830eb2e" memberName="arpDirectionCombo_"
            virtualName="ComboBox" explicitFocusOrder="0" pos="43.898% 12.694% 9.091% 20"
            editable="0" layout="33" items="Up&#10;Down&#10;Up &amp; Down&#10;As played&#10;Random&#10;Chord&#10;Rotate Up&#10;Rotate Down&#10;Rotate U&amp;D&#10;Shift Up&#10;Shift Down&#10;Shift U&amp;D&#10;"
            textWhenNonSelected="" textWhenNoItems="(no choices)"/>
  <SLIDER name="Arp octave" id="1cb995267258f0bb" memberName="arpOctavleSlider_"
          virtualName="Slider" explicitFocusOrder="0" pos="29.763% 14.147% 9.091% 12.209%"
          min="1.0" max="3.0" int="1.0" style="RotaryVerticalDrag" textBoxPos="TextBoxBelow"
          textBoxEditable="1" textBoxWidth="40" textBoxHeight="20" skewFactor="1.0"
          needsCallback="1"/>
  <COMBOBOX name="Arp pattern" id="4ab8dec3ec103766" memberName="arpPatternCombo_"
            virtualName="ComboBox" explicitFocusOrder="0" pos="59.153% 12.694% 9.091% 20"
            editable="0" layout="33" items="1&#10;2&#10;3&#10;4&#10;5&#10;6&#10;7&#10;8&#10;9&#10;10&#10;11&#10;12&#10;13&#10;14&#10;15&#10;16&#10;17&#10;18&#10;19&#10;20&#10;21&#10;22&#10;User 1&#10;User 2&#10;User 3&#10;User 4&#10;"
            textWhenNonSelected="" textWhenNoItems="(no choices)"/>
  <COMBOBOX name="Arp division" id="40d9cbf865d21a6d" memberName="arpDivisionCombo_"
            virtualName="ComboBox" explicitFocusOrder="0" pos="43.898% 24.128% 9.091% 20"
            editable="0" layout="33" items="2/1&#10;3/2&#10;1/1&#10;3/4&#10;2/3&#10;1/2&#10;3/8&#10;1/3&#10;1/4&#10;1/6&#10;1/8&#10;1/12&#10;1/16&#10;1/24&#10;1/32&#10;1/48&#10;1/96"
            textWhenNonSelected="" textWhenNoItems="(no choices)"/>
  <COMBOBOX name="Arp duration" id="40f06b2b6126c25d" memberName="arpDurationCombo_"
            virtualName="ComboBox" explicitFocusOrder="0" pos="59.153% 24.128% 9.091% 20"
            editable="0" layout="33" items="2/1&#10;3/2&#10;1/1&#10;3/4&#10;2/3&#10;1/2&#10;3/8&#10;1/3&#10;1/4&#10;1/6&#10;1/8&#10;1/12&#10;1/16&#10;1/24&#10;1/32&#10;1/48&#10;1/96"
            textWhenNonSelected="" textWhenNoItems="(no choices)"/>
  <COMBOBOX name="Arp latch" id="3072fb2928d8c8f4" memberName="arpLatchCombo_"
            virtualName="ComboBox" explicitFocusOrder="0" pos="81.071% 18.992% 9.091% 20"
            editable="0" layout="33" items="Off&#10;On" textWhenNonSelected=""
            textWhenNoItems="(no choices)"/>
  <GROUPCOMPONENT name="Filter group" id="ef53faceed268e04" memberName="filterGroupComponent_"
                  virtualName="" explicitFocusOrder="0" pos="9.091% 36.337% 81.818% 20.736%"
                  outlinecol="749fad" textcol="fff5f5dc" title="Filter" textpos="33"/>
  <LABEL name="filter param1 label" id="ad964c1a500045d4" memberName="filterParam1Label_"
         virtualName="" explicitFocusOrder="0" pos="45.517% 38.081% 9.091% 20"
         edTextCol="ff000000" edBkgCol="0" labelText="Param1" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="12"/>
  <SLIDER name="Filter param1" id="c05a5ec6435b8dba" memberName="filterParam1Slider_"
          virtualName="Slider" explicitFocusOrder="0" pos="45.517% 41.473% 9.091% 12.209%"
          min="0.0" max="1.0" int="0.01" style="RotaryVerticalDrag" textBoxPos="TextBoxBelow"
          textBoxEditable="1" textBoxWidth="40" textBoxHeight="20" skewFactor="1.0"
          needsCallback="1"/>
  <LABEL name="filter param2 label" id="8e05a7e79e0d078c" memberName="filterParam2Label_"
         virtualName="" explicitFocusOrder="0" pos="54.483% 37.694% 9.091% 20"
         edTextCol="ff000000" edBkgCol="0" labelText="Param2" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="12"/>
  <SLIDER name="Filter param2" id="d542ada05f27098e" memberName="filterParam2Slider_"
          virtualName="Slider" explicitFocusOrder="0" pos="54.483% 41.667% 9.091% 12.209%"
          min="0.0" max="1.0" int="0.01" style="RotaryVerticalDrag" textBoxPos="TextBoxBelow"
          textBoxEditable="1" textBoxWidth="40" textBoxHeight="20" skewFactor="1.0"
          needsCallback="1"/>
  <LABEL name="filter gain label" id="1739e718e2bf97c" memberName="filterGainLabel_"
         virtualName="" explicitFocusOrder="0" pos="72.727% 37.694% 9.091% 20"
         edTextCol="ff000000" edBkgCol="0" labelText="Gain" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="12"/>
  <SLIDER name="Filter gain" id="4d28a9c9b11da6ce" memberName="filterGainSlider_"
          virtualName="Slider" explicitFocusOrder="0" pos="72.727% 41.473% 9.091% 12.209%"
          min="0.0" max="2.0" int="0.01" style="RotaryVerticalDrag" textBoxPos="TextBoxBelow"
          textBoxEditable="1" textBoxWidth="40" textBoxHeight="20" skewFactor="1.0"
          needsCallback="1"/>
  <COMBOBOX name="Arp clock" id="1b23d19ebc4cb655" memberName="arpClockComboBox_"
            virtualName="" explicitFocusOrder="0" pos="3.362% 12.694% 9.091% 20"
            editable="0" layout="33" items="Off&#10;Internal&#10;External&#10;"
            textWhenNonSelected="Off" textWhenNoItems="Off"/>
  <LABEL name="clock label" id="6a7e1148cc077687" memberName="clockLabel_"
         virtualName="" explicitFocusOrder="0" pos="5.044% 6.298% 64 24"
         edTextCol="ff000000" edBkgCol="0" labelText="Clock:&#10;" editableSingleClick="0"
         editableDoubleClick="0" focusDiscardsChanges="0" fontname="Default font"
         fontsize="15.0" kerning="0.0" bold="0" italic="0" justification="33"/>
  <COMBOBOX name="Filter type" id="599ad67e6f27bfd7" memberName="filterComboBox_"
            virtualName="" explicitFocusOrder="0" pos="18.182% 45.155% 18.182% 20"
            editable="0" layout="33" items="" textWhenNonSelected="Off" textWhenNoItems="Off"/>
</JUCER_COMPONENT>

END_JUCER_METADATA
*/
#endif



