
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

#include "PanelModulation.h"






struct NameAndId sourceNameInit[] = { { "None",	0, 0},
	{ "lfo 1",	1, 0 },
	{ "lfo 2",	2, 0 },
	{ "lfo 3",	3, 0 },
	{ "Free Env 1",	4, 0 },
	{ "Free Env 2",	5, 0 },
	{ "Step Seq 1",	6, 0 },
	{ "Step Seq 2",	7, 0 },
	{ "Mod Wheel",	8, 0 },
	{ "Pitch Bend",	9, 0 },
	{ "After touch",	10, 0 },
	{ "Velocity",	11, 0 },
	{ "Note1",	12, 0 },
	{ "Note2",	17, 0 },
	{ "Breath CC2",	18, 0 },
	{ "Performance 1",	13, 0 },
	{ "Performance 2",	14, 0 },
	{ "Performance 3",	15, 0 },
	{ "Performance 4",	16, 0 },
	{ "MPE CC74",	19, 0 },
	{ "Random",	20, 0 },
	{ "Polyphonic Aftertouch", 21, PROPERTY_PREENFM3 },
	{ "User CC1", 22, PROPERTY_PREENFM3 },
	{ "User CC2", 23, PROPERTY_PREENFM3 },
	{ "User CC3", 24, PROPERTY_PREENFM3 },
	{ "User CC4", 25, PROPERTY_PREENFM3 },
	{ "-- pfm3 only", 21, PROPERTY_PREENFM2 },
	{ "-- pfm3 only", 22, PROPERTY_PREENFM2 },
	{ "-- pfm3 only", 23, PROPERTY_PREENFM2 },
	{ "-- pfm3 only", 24, PROPERTY_PREENFM2 },
	{ "-- pfm3 only", 25, PROPERTY_PREENFM2 },
	{ "", 0, 0 }
};


struct NameAndId destNameInit[] = {
	{ "None", 0, 0},
	{ "Gate",1, 0 },
	{ "Index Modulation ",2, 0 },
	{ "Index Modulation 2",3, 0 },
	{ "Index Modulation 3",4, 0 },
	{ "Index Modulation 4",5, 0 },
	{ "Feedback Modulation",48, PROPERTY_PREENFM3 },
	{ "All Mod. Indexes",6, 0 },
	{ "Mix 1",7 , 0 },
	{ "Pan 1",8 , 0 },
	{ "Mix 2",9, 0 },
	{ "Pan 2",10, 0 },
	{ "Mix 3",11, 0 },
	{ "Pan 3",12, 0 },
	{ "Mix 4",13, 0 },
	{ "Pan 4",14, 0 },
	{ "All Mixes",15, 0 },
	{ "All Pans",16, 0 },
	{ "Op1 Frequency",17, 0 },
	{ "Op2 Frequency",18, 0 },
	{ "Op3 Frequency",19, 0 },
	{ "Op4 Frequency",20, 0 },
	{ "Op5 Frequency",21, 0 },
	{ "Op6 Frequency",22, 0 },
	{ "All Op Frequencies",23, 0 },
	{ "All Op Freq Harmonic",43, 0 },
	{ "Op1 Attack",24, 0 },
	{ "Op2 Attack",25, 0 },
	{ "Op3 Attack",26, 0 },
	{ "Op4 Attack",27, 0 },
	{ "Op5 Attack",28, 0 },
	{ "Op6 Attack",29, 0 },
	{ "Carrier Attacks",30, 0 },
	{ "Carrier Decays",44, 0 },
	{ "Carrier Releases",31, 0 },
	{ "Modulator Attacks",45, 0 },
	{ "Modulator Decays",46, 0 },
	{ "Modulator Releases",47, 0 },
	{ "Mtx Multiplier 1",32, 0 },
	{ "Mtx Multiplier 2",33, 0 },
	{ "Mtx Multiplier 3",34, 0 },
	{ "Mtx Multiplier 4",35, 0 },
	{ "lfo 1 Frequency",36, 0 },
	{ "lfo 2 Frequency",37, 0 },
	{ "lfo 3 Frequency",38, 0 },
	{ "Free Env2 Silence",39, 0 },
	{ "Step Seq 1 gate",40, 0 },
	{ "Step Seq 1 start",48, PROPERTY_PREENFM2 },
	{ "Step Seq 2 gate",41, 0 },
	{ "Step Seq 2 start",49, PROPERTY_PREENFM2 },
	{ "Filter frequency", 42, 0 },
	{ "-- pfm2 only", 49, PROPERTY_PREENFM3 },
	{ "", 0, 0 }
};




//==============================================================================
PanelModulation::PanelModulation ()
{
	sourceList = std::make_unique<ListProperty>("sources", ".sources.xml");
	sourceList->init(sourceNameInit);
	NameAndId* sourcesNameAndId = sourceList->getList();

	destList = std::make_unique<ListProperty>("dest", ".dest.xml");
	destList->init(destNameInit);
	NameAndId* destNameAndId = destList->getList();


    matrixGroup.reset (new juce::GroupComponent ("matrix group",
                                                 TRANS("Matrix")));
    addAndMakeVisible (matrixGroup.get());
    matrixGroup->setColour (juce::GroupComponent::outlineColourId, juce::Colour (0xff749fad));
    matrixGroup->setColour (juce::GroupComponent::textColourId, juce::Colour (0xff749fad));

    lfoGroup.reset (new juce::GroupComponent ("lfo group",
                                              juce::String()));
    addAndMakeVisible (lfoGroup.get());
    lfoGroup->setColour (juce::GroupComponent::outlineColourId, juce::Colour (0xff749fad));
    lfoGroup->setColour (juce::GroupComponent::textColourId, juce::Colour (0xff749fad));

    env1Group.reset (new juce::GroupComponent ("env 1 group",
                                               TRANS("Free Enveloppe 1")));
    addAndMakeVisible (env1Group.get());
    env1Group->setColour (juce::GroupComponent::outlineColourId, juce::Colour (0xff749fad));
    env1Group->setColour (juce::GroupComponent::textColourId, juce::Colour (0xff749fad));

    env2Group.reset (new juce::GroupComponent ("env 2 group",
                                               TRANS("Free Enveloppe 2")));
    addAndMakeVisible (env2Group.get());
    env2Group->setColour (juce::GroupComponent::outlineColourId, juce::Colour (0xff749fad));
    env2Group->setColour (juce::GroupComponent::textColourId, juce::Colour (0xff749fad));

    stepSeqGroup.reset (new juce::GroupComponent ("step sequencer group",
                                                  juce::String()));
    addAndMakeVisible (stepSeqGroup.get());
    stepSeqGroup->setColour (juce::GroupComponent::outlineColourId, juce::Colour (0xff749fad));
    stepSeqGroup->setColour (juce::GroupComponent::textColourId, juce::Colour (0xff749fad));



	// LFO
	for (int k = 0; k < NUMBER_OF_LFO; k++) {
		lfoButton[k] = std::make_unique<TextButton>("lfo button");
		addAndMakeVisible(*lfoButton[k]);
		lfoButton[k]->setButtonText("LFO " + String(k + 1));
		lfoButton[k]->addListener(this);
		lfoButton[k]->setClickingTogglesState(true);
		lfoButton[k]->setRadioGroupId(4243);
		lfoButton[k]->setConnectedEdges((k != 0 ? Button::ConnectedOnLeft : 0) | (k != NUMBER_OF_LFO - 1 ? Button::ConnectedOnRight : 0));

		lfoShape[k] = std::make_unique<ComboBox>("LFO" + String(k + 1) + " Shape");
		addAndMakeVisible(*lfoShape[k]);
		lfoShape[k]->setEditableText(false);
		lfoShape[k]->setJustificationType(Justification::left);
		lfoShape[k]->setColour(ComboBox::buttonColourId, Colours::blue);
		lfoShape[k]->addItem("Sin", 1);
		lfoShape[k]->addItem("Saw", 2);
		lfoShape[k]->addItem("Triangle", 3);
		lfoShape[k]->addItem("Square", 4);
		lfoShape[k]->addItem("Random", 5);
		lfoShape[k]->setScrollWheelEnabled(true);
		lfoShape[k]->setSelectedId(1);
		lfoShape[k]->addListener(this);

		lfoPhase[k] = std::make_unique<SliderPfm2>("LFO" + String(k + 1) + " Phase");
		addAndMakeVisible(*lfoPhase[k]);
		lfoPhase[k]->setRange(0, 1.0f, .01f);
		lfoPhase[k]->setSliderStyle(Slider::RotaryVerticalDrag);
		lfoPhase[k]->setTextBoxStyle(Slider::TextBoxBelow, false, 40, 16);
		lfoPhase[k]->setDoubleClickReturnValue(true, 0.0f);
		lfoPhase[k]->setValue(0, dontSendNotification);
		lfoPhase[k]->addListener(this);


		lfoExtMidiSync[k] = std::make_unique<ComboBox>("LFO" + String(k + 1) + " External Sync");
		addAndMakeVisible(*lfoExtMidiSync[k]);
		lfoExtMidiSync[k]->setEditableText(false);
		lfoExtMidiSync[k]->setJustificationType(Justification::left);
		lfoExtMidiSync[k]->setColour(ComboBox::buttonColourId, Colours::blue);
		lfoExtMidiSync[k]->addItem("Internal", 9990);
		lfoExtMidiSync[k]->addItem("MC/16", 10000);
		lfoExtMidiSync[k]->addItem("MC/8", 10010);
		lfoExtMidiSync[k]->addItem("MC/4", 10020);
		lfoExtMidiSync[k]->addItem("MC/2", 10030);
		lfoExtMidiSync[k]->addItem("MC", 10040);
		lfoExtMidiSync[k]->addItem("MC*2", 10050);
		lfoExtMidiSync[k]->addItem("MC*3", 10060);
		lfoExtMidiSync[k]->addItem("MC*4", 10070);
		lfoExtMidiSync[k]->addItem("MC*8", 10080);
		lfoExtMidiSync[k]->setScrollWheelEnabled(true);
		lfoExtMidiSync[k]->setSelectedId(9990);
		lfoExtMidiSync[k]->addListener(this);

		lfoFrequency[k] = std::make_unique<SliderPfm2>("LFO" + String(k + 1) + " Frequency");
		addAndMakeVisible(*lfoFrequency[k]);
		lfoFrequency[k]->setRange(0, 99.9f, .01f);
		lfoFrequency[k]->setSliderStyle(Slider::RotaryVerticalDrag);
		lfoFrequency[k]->setTextBoxStyle(Slider::TextBoxBelow, false, 40, 16);
		lfoFrequency[k]->setDoubleClickReturnValue(true, 3.0f);
		lfoFrequency[k]->setValue(3.0f, dontSendNotification);
		lfoFrequency[k]->addListener(this);

		lfoBias[k] = std::make_unique<SliderPfm2>("LFO" + String(k + 1) + " Bias");
		addAndMakeVisible(*lfoBias[k]);
		lfoBias[k]->setRange(-1.0f, 1.0f, .01f);
		lfoBias[k]->setSliderStyle(Slider::LinearVertical);
		lfoBias[k]->setTextBoxStyle(Slider::TextBoxBelow, false, 40, 16);
		lfoBias[k]->setDoubleClickReturnValue(true, 0.0f);
		lfoBias[k]->setValue(0.0f, dontSendNotification);
		lfoBias[k]->addListener(this);

		lfoKSync[k] = std::make_unique<SliderPfm2>("LFO" + String(k + 1) + " KeySync time");
		addAndMakeVisible(*lfoKSync[k]);
		lfoKSync[k]->setRange(0.0f, 16.0f, .01f);
		lfoKSync[k]->setSliderStyle(Slider::RotaryVerticalDrag);
		lfoKSync[k]->setTextBoxStyle(Slider::TextBoxBelow, false, 40, 16);
		lfoKSync[k]->setDoubleClickReturnValue(true, 0.0f);
		lfoKSync[k]->setValue(0.0f, dontSendNotification);
		lfoKSync[k]->addListener(this);

		lfoKsynOnOff[k] = std::make_unique<ComboBox>("LFO" + String(k + 1) + " KeySync");
		addAndMakeVisible(*lfoKsynOnOff[k]);
		lfoKsynOnOff[k]->setEditableText(false);
		lfoKsynOnOff[k]->setJustificationType(Justification::left);
		lfoKsynOnOff[k]->setColour(ComboBox::buttonColourId, Colours::blue);
		lfoKsynOnOff[k]->addItem("Off", 1);
		lfoKsynOnOff[k]->addItem("On", 2);
		lfoKsynOnOff[k]->setScrollWheelEnabled(true);
		lfoKsynOnOff[k]->setSelectedId(2);
		lfoKsynOnOff[k]->addListener(this);

	}

	lfoButton[0]->setToggleState(true, sendNotification);

	lfoPhaseLabel = std::make_unique<Label>("LFO phase label", "Phase");
	addAndMakeVisible(*lfoPhaseLabel);
	lfoPhaseLabel->setJustificationType(Justification::centredTop);

	lfoFrequencyLabel = std::make_unique<Label>("LFO freq label", "Frequency");
	addAndMakeVisible(*lfoFrequencyLabel);
	lfoFrequencyLabel->setJustificationType(Justification::centredTop);

	lfoBiasLabel = std::make_unique<Label>("LFO bias label", "Bias");
	addAndMakeVisible(*lfoBiasLabel);
	lfoBiasLabel->setJustificationType(Justification::centredTop);

	lfoKSynLabel = std::make_unique<Label>("LFO ksyn label", "Note Sync");
	addAndMakeVisible(*lfoKSynLabel);
	lfoKSynLabel->setJustificationType(Justification::centredTop);


	for (int k = 0; k < NUMBER_OF_STEP_SEQ; k++) {
		stepSeqExtMidiSync[k] = std::make_unique<ComboBox>("Step Seq " + String(k + 1) + " External Sync");
		addAndMakeVisible(*stepSeqExtMidiSync[k]);
		stepSeqExtMidiSync[k]->setEditableText(false);
		stepSeqExtMidiSync[k]->setColour(ComboBox::buttonColourId, Colours::blue);
		stepSeqExtMidiSync[k]->setJustificationType(Justification::left);
		stepSeqExtMidiSync[k]->addItem("Internal", 240);
		stepSeqExtMidiSync[k]->addItem("MC/4", 241);
		stepSeqExtMidiSync[k]->addItem("MC/2", 242);
		stepSeqExtMidiSync[k]->addItem("MC", 243);
		stepSeqExtMidiSync[k]->addItem("MC*2", 244);
		stepSeqExtMidiSync[k]->addItem("MC*4", 245);
		stepSeqExtMidiSync[k]->setScrollWheelEnabled(true);
		stepSeqExtMidiSync[k]->setSelectedId(1);
		stepSeqExtMidiSync[k]->addListener(this);

		stepSeqBPM[k] = std::make_unique<SliderPfm2>("Step Seq " + String(k + 1) + " BPM");
		addAndMakeVisible(*stepSeqBPM[k]);
		stepSeqBPM[k]->setRange(10, 240.0f, 1.0f);
		stepSeqBPM[k]->setSliderStyle(Slider::RotaryVerticalDrag);
		stepSeqBPM[k]->setTextBoxStyle(Slider::TextBoxLeft, false, 35, 16);
		stepSeqBPM[k]->setDoubleClickReturnValue(true, 3.0f);
		stepSeqBPM[k]->setValue(3.0f, dontSendNotification);
		stepSeqBPM[k]->addListener(this);

		stepSeqGate[k] = std::make_unique<SliderPfm2>("Step Seq " + String(k + 1) + " Gate");
		addAndMakeVisible(*stepSeqGate[k]);
		stepSeqGate[k]->setRange(0.0f, 1.0f, 0.01f);
		stepSeqGate[k]->setSliderStyle(Slider::LinearHorizontal);
		stepSeqGate[k]->setTextBoxStyle(Slider::TextBoxBelow, false, 35, 16);
		stepSeqGate[k]->setDoubleClickReturnValue(true, 0.5f);
		stepSeqGate[k]->setValue(0.5f, dontSendNotification);
		stepSeqGate[k]->addListener(this);

		stepSequencer[k] = std::make_unique<StepSequencer>(16, 16, 100 /* TOC CHANGE !!!!!*/);
		addAndMakeVisible(*stepSequencer[k]);
		stepSequencer[k]->setBounds(16, 368, 500, 120);
		stepSequencer[k]->setName("Step Seq " + String(k + 1));
		stepSequencer[k]->addListener(this);

		stepSeqButton[k] = std::make_unique<TextButton>("step sequencer button");
		stepSeqButton[k]->setBounds(16 + 80 * k, 336, 80, 20);
		stepSeqButton[k]->setButtonText(TRANS("Sequencer " + String(k + 1)));
		stepSeqButton[k]->addListener(this);
		stepSeqButton[k]->setClickingTogglesState(true);
		stepSeqButton[k]->setRadioGroupId(4242);
		stepSeqButton[k]->setConnectedEdges((k != 0 ? Button::ConnectedOnLeft : 0) | (k != NUMBER_OF_STEP_SEQ - 1 ? Button::ConnectedOnRight : 0));
		addAndMakeVisible(*stepSeqButton[k]);
	}
	stepSeqButton[0]->setToggleState(true, sendNotification);

	stepSeqBPMLabel = std::make_unique<Label>("step seq label", "BPM");
	addAndMakeVisible(*stepSeqBPMLabel);
	stepSeqBPMLabel->setJustificationType(Justification::centred);

	stepSeqGateLabel = std::make_unique<Label>("step seq get label", "Gate");
	addAndMakeVisible(*stepSeqGateLabel);
	stepSeqBPMLabel->setJustificationType(Justification::centred);


	for (int r = 0; r < NUMBER_OF_MATRIX_ROW; r++) {
		matrixRowLabel[r] = std::make_unique<Label>(String("matrix label ") + String(r + 1), String(r + 1));
		addAndMakeVisible(*matrixRowLabel[r]);
		matrixRowLabel[r]->setJustificationType(Justification::centred);

		matrixMultipler[r] = std::make_unique<SliderPfm2>("Mtx" + String(r + 1) + " Multiplier");
		addAndMakeVisible(*matrixMultipler[r]);
		matrixMultipler[r]->setRange(-10.0f, 10.0f, .01f);
		matrixMultipler[r]->setSliderStyle(Slider::RotaryVerticalDrag);
		matrixMultipler[r]->setTextBoxStyle(Slider::TextBoxLeft, false, 40, 18);
		matrixMultipler[r]->setDoubleClickReturnValue(true, 0.0f);
		matrixMultipler[r]->setValue(0.0f, dontSendNotification);
		matrixMultipler[r]->addListener(this);

		matrixSource[r] = std::make_unique<ComboBox>("Mtx" + String(r + 1) + " Source");
		addAndMakeVisible(*matrixSource[r]);
		matrixSource[r]->setEditableText(false);
		matrixSource[r]->setJustificationType(Justification::centred);
		matrixSource[r]->setColour(ComboBox::buttonColourId, Colours::blue);
		for (int i = 0; sourcesNameAndId[i].name != ""; i++) {
			if (sourcesNameAndId[i].preenfmTarget == 0 || sourcesNameAndId[i].preenfmTarget == PROPERTY_PREENFM2) {
				matrixSource[r]->addItem(sourcesNameAndId[i].name, (sourcesNameAndId[i].id + 1));
			}
		}
		matrixSource[r]->setSelectedId(1);
		matrixSource[r]->setScrollWheelEnabled(true);
		matrixSource[r]->addListener(this);

		matrixDestination1[r] = std::make_unique<ComboBox>("Mtx" + String(r + 1) + " Destination1");
		addAndMakeVisible(*matrixDestination1[r]);
		matrixDestination1[r]->setEditableText(false);
		matrixDestination1[r]->setJustificationType(Justification::centred);
		matrixDestination1[r]->setColour(ComboBox::buttonColourId, Colours::blue);
		for (int di = 0; destNameAndId[di].name != ""; di++) {
			if (destNameAndId[di].preenfmTarget == 0 || destNameAndId[di].preenfmTarget == PROPERTY_PREENFM2) {
				matrixDestination1[r]->addItem(destNameAndId[di].name, (destNameAndId[di].id + 1));
			}
		}
		matrixDestination1[r]->setSelectedId(1);
		matrixDestination1[r]->setScrollWheelEnabled(true);
		matrixDestination1[r]->addListener(this);

        matrixDestination2[r] = std::make_unique<ComboBox>("Mtx" + String(r + 1) + " Destination2");
        addAndMakeVisible(*matrixDestination2[r]);
        matrixDestination2[r]->setEditableText(false);
        matrixDestination2[r]->setJustificationType(Justification::centred);
        matrixDestination2[r]->setColour(ComboBox::buttonColourId, Colours::blue);
        for (int di = 0; destNameAndId[di].name != ""; di++) {
			if (destNameAndId[di].preenfmTarget == 0 || destNameAndId[di].preenfmTarget == PROPERTY_PREENFM2) {
				matrixDestination2[r]->addItem(destNameAndId[di].name, (destNameAndId[di].id + 1));
			}
        }
        matrixDestination2[r]->setSelectedId(1);
        matrixDestination2[r]->setScrollWheelEnabled(true);
        matrixDestination2[r]->addListener(this);
    }

	enveloppeFree1 = std::make_unique<EnveloppeFree1>(127);
	addAndMakeVisible(*enveloppeFree1);
	enveloppeFree1->setName(TRANS("Free Env 1"));

	enveloppeFree2 = std::make_unique<EnveloppeFree2>(127);
	addAndMakeVisible(*enveloppeFree2);
	enveloppeFree2->setName(TRANS("Free Env 2"));

	enveloppeFree2LoopLabel = std::make_unique<Label>("Freen Env 2 Loop label", "Loop");
	addAndMakeVisible(*enveloppeFree2LoopLabel);

	enveloppeFree2Loop = std::make_unique<ComboBox>("Free Env 2 Loop");
	addAndMakeVisible(*enveloppeFree2Loop);
	enveloppeFree2Loop->setEditableText(false);
	enveloppeFree2Loop->setJustificationType(Justification::centred);
	enveloppeFree2Loop->addItem("None", 1);
	enveloppeFree2Loop->addItem("Silence", 2);
	enveloppeFree2Loop->addItem("Attack", 3);
	enveloppeFree2Loop->setSelectedId(1);
	enveloppeFree2Loop->addListener(this);

    setSize (900, 700);


	eventsToAdd = nullptr;
	initialized = false;
}

PanelModulation::~PanelModulation()
{

    matrixGroup = nullptr;
    lfoGroup = nullptr;
    env1Group = nullptr;
    env2Group = nullptr;
    stepSeqGroup = nullptr;


}

//==============================================================================
void PanelModulation::paint (juce::Graphics&)
{
}

void PanelModulation::resized()
{

    matrixGroup->setBounds (proportionOfWidth (0.5977f), proportionOfHeight (0.0095f), proportionOfWidth (0.3949f), proportionOfHeight (0.9794f));
    lfoGroup->setBounds (proportionOfWidth (0.0000f), proportionOfHeight (0.0095f), proportionOfWidth (0.5903f), proportionOfHeight (0.2298f));
    env1Group->setBounds (proportionOfWidth (0.0000f), proportionOfHeight (0.2441f), proportionOfWidth (0.5903f), proportionOfHeight (0.1854f));
    env2Group->setBounds (proportionOfWidth (0.0000f), proportionOfHeight (0.4295f), proportionOfWidth (0.5903f), proportionOfHeight (0.1854f));
    stepSeqGroup->setBounds (proportionOfWidth (0.0000f), proportionOfHeight (0.6101f), proportionOfWidth (0.5903f), proportionOfHeight (0.3803f));

	lfoPhaseLabel->setBounds(proportionOfWidth(0.48f), proportionOfHeight(0.04f), proportionOfWidth(0.080f), 20);
	lfoFrequencyLabel->setBounds(proportionOfWidth(0.21f), proportionOfHeight(0.04f), proportionOfWidth(0.080f), 20);
	lfoBiasLabel->setBounds(proportionOfWidth(0.30f), proportionOfHeight(0.04f), proportionOfWidth(0.080f), 20);
	lfoKSynLabel->setBounds(proportionOfWidth(0.39f), proportionOfHeight(0.04f), proportionOfWidth(0.080f), 20);
	for (int k = 0; k < NUMBER_OF_LFO; k++) {
		lfoButton[k]->setBounds(2 + 60 * k, proportionOfHeight(0.01f) + 9, 60, 26);
		lfoShape[k]->setBounds(proportionOfWidth(0.07f), proportionOfHeight(0.12f), proportionOfWidth(0.08f), 20);
		lfoPhase[k]->setBounds(proportionOfWidth(0.48f), proportionOfHeight(0.10f), proportionOfWidth(0.08f), proportionOfHeight(0.1f));
		lfoExtMidiSync[k]->setBounds(proportionOfWidth(0.21f), proportionOfHeight(0.08f), proportionOfWidth(0.08f), 20);
		lfoFrequency[k]->setBounds(proportionOfWidth(0.21f), proportionOfHeight(0.12f), proportionOfWidth(0.08f), proportionOfHeight(0.1f));
		lfoBias[k]->setBounds(proportionOfWidth(0.30f), proportionOfHeight(0.06f), proportionOfWidth(0.08f), proportionOfHeight(0.16f));
		lfoKsynOnOff[k]->setBounds(proportionOfWidth(0.39f), proportionOfHeight(0.08f), proportionOfWidth(0.08f), 20);
		lfoKSync[k]->setBounds(proportionOfWidth(0.39f), proportionOfHeight(0.12f), proportionOfWidth(0.08f), proportionOfHeight(0.1f));
	}

	stepSeqBPMLabel->setBounds(proportionOfWidth(0.25f), proportionOfHeight(0.66f), 40, 20);
	stepSeqGateLabel->setBounds(proportionOfWidth(0.46f), proportionOfHeight(0.66f), 60, 20);
	for (int k = 0; k < NUMBER_OF_STEP_SEQ; k++) {
		stepSeqButton[k]->setBounds(2 + 100 * k, proportionOfHeight(0.61f) + 9, 100, 26);
		stepSequencer[k]->setBounds(proportionOfWidth(0.02f), proportionOfHeight(0.78f), proportionOfWidth(0.55f), proportionOfHeight(0.20f));
		stepSeqExtMidiSync[k]->setBounds(proportionOfWidth(0.29f) + 10, proportionOfHeight(0.66f), 80, 20);
		stepSeqBPM[k]->setBounds(proportionOfWidth(0.27f), proportionOfHeight(0.69f), 80, 60);
		stepSeqGate[k]->setBounds(proportionOfWidth(0.46f) + 20 - proportionOfWidth(0.08f), proportionOfHeight(0.70f), proportionOfWidth(0.16f), 40);
	}

	for (int r = 0; r < NUMBER_OF_MATRIX_ROW; r++) {
		matrixRowLabel[r]->setBounds(proportionOfWidth(0.60f), proportionOfHeight(.06f + .08f * r), proportionOfWidth(0.03f), 20);
		matrixSource[r]->setBounds(proportionOfWidth(0.63f), proportionOfHeight(.06f + .08f * r), proportionOfWidth(0.10f), 20);
		matrixMultipler[r]->setBounds(proportionOfWidth(0.74f), proportionOfHeight(.034f + .08f * r), proportionOfWidth(0.12f), proportionOfHeight(0.088f));
		matrixDestination1[r]->setBounds(proportionOfWidth(0.86f), proportionOfHeight(.042f + .08f * r), proportionOfWidth(0.12f), 18);
        matrixDestination2[r]->setBounds(proportionOfWidth(0.86f), proportionOfHeight(.074f + .08f * r), proportionOfWidth(0.12f), 18);
	}
	enveloppeFree1->setBounds(proportionOfWidth(0.02f), proportionOfHeight(0.27f), proportionOfWidth(0.55f), proportionOfHeight(0.14f));
	enveloppeFree2->setBounds(proportionOfWidth(0.02f), proportionOfHeight(0.46f), proportionOfWidth(0.55f), proportionOfHeight(0.14f));

	enveloppeFree2LoopLabel->setBounds(proportionOfWidth(0.42f), proportionOfHeight(.55f), 60, 20);
	enveloppeFree2Loop->setBounds(proportionOfWidth(0.47f), proportionOfHeight(.55f), 80, 20);

}




void PanelModulation::buttonClicked(Button* buttonThatWasClicked) {
	bool lfoButtonClicked = false;
	for (int k = 0; k < NUMBER_OF_LFO; k++) {
		if (buttonThatWasClicked == lfoButton[k].get()) {
			lfoButtonClicked = true;
		}
	}
	if (lfoButtonClicked) {
		for (int k = 0; k < NUMBER_OF_LFO; k++) {
			if (buttonThatWasClicked == lfoButton[k].get()) {
				lfoShape[k]->setVisible(true);
				lfoPhase[k]->setVisible(true);
				lfoExtMidiSync[k]->setVisible(true);
				lfoFrequency[k]->setVisible(true);
				lfoBias[k]->setVisible(true);
				lfoKSync[k]->setVisible(true);
				lfoKsynOnOff[k]->setVisible(true);

			}
			else {
				lfoShape[k]->setVisible(false);
				lfoPhase[k]->setVisible(false);
				lfoExtMidiSync[k]->setVisible(false);
				lfoFrequency[k]->setVisible(false);
				lfoBias[k]->setVisible(false);
				lfoKSync[k]->setVisible(false);
				lfoKsynOnOff[k]->setVisible(false);
			}
		}
		return;
	}
	bool stepButtonClicked = false;
	for (int k = 0; k < NUMBER_OF_STEP_SEQ; k++) {
		if (buttonThatWasClicked == stepSeqButton[k].get()) {
			stepButtonClicked = true;
		}
	}
	if (stepButtonClicked) {
		for (int k = 0; k < NUMBER_OF_STEP_SEQ; k++) {
			if (buttonThatWasClicked == stepSeqButton[k].get()) {
				stepSequencer[k]->setVisible(true);
				stepSeqBPM[k]->setVisible(true);
				stepSeqExtMidiSync[k]->setVisible(true);
				stepSeqGate[k]->setVisible(true);
			}
			else {
				stepSequencer[k]->setVisible(false);
				stepSeqBPM[k]->setVisible(false);
				stepSeqExtMidiSync[k]->setVisible(false);
				stepSeqGate[k]->setVisible(false);
			}
		}
		return;
	}


}
void PanelModulation::sliderValueChanged(Slider* sliderThatWasMoved) {
	sliderValueChanged(sliderThatWasMoved, true);
}

void PanelModulation::sliderValueChanged(Slider* sliderThatWasMoved, bool fromPluginUI)
{
	// Update the value if the change comes from the UI
	if (fromPluginUI) {
		AudioProcessorParameter * parameterReady = parameterMap_[sliderThatWasMoved->getName()];
		if (parameterReady != nullptr) {
			float value = (float)sliderThatWasMoved->getValue();
			((Pfm2Parameter*)parameterReady)->setRealValue(value);
		}
	}
	for (int k = 0; k < NUMBER_OF_LFO; k++) {
		if (sliderThatWasMoved == lfoFrequency[k].get() && lfoExtMidiSync[k]->getSelectedId() != 9990) {
			lfoFrequency[k]->setEnabled(true);
			lfoExtMidiSync[k]->setSelectedId(9990, dontSendNotification);
		}

		if (sliderThatWasMoved == lfoKSync[k].get() && lfoKsynOnOff[k]->getSelectedId() != 2) {
			lfoKSync[k]->setEnabled(true);
			lfoKsynOnOff[k]->setSelectedId(2, dontSendNotification);
		}
	}

	for (int k = 0; k < NUMBER_OF_STEP_SEQ; k++) {
		if (sliderThatWasMoved == stepSeqBPM[k].get() && stepSeqExtMidiSync[k]->getSelectedId() != 240) {
			stepSeqBPM[k]->setEnabled(true);
			stepSeqExtMidiSync[k]->setSelectedId(240, dontSendNotification);
		}
	}
}

void PanelModulation::comboBoxChanged(ComboBox* comboBoxThatHasChanged) {
	comboBoxChanged(comboBoxThatHasChanged, true);
}

void PanelModulation::comboBoxChanged(ComboBox* comboBoxThatHasChanged, bool fromPluginUI) {
	// Update the value if the change comes from the UI
	if (fromPluginUI) {
		AudioProcessorParameter * parameterReady = parameterMap_[comboBoxThatHasChanged->getName()];
		if (parameterReady != nullptr) {
			float value = (float)comboBoxThatHasChanged->getSelectedId();
			((Pfm2Parameter*)parameterReady)->setRealValue(value);
		}
	}

	for (int k = 0; k < NUMBER_OF_LFO; k++) {
		if (comboBoxThatHasChanged == lfoExtMidiSync[k].get()) {
			// Refresh Ksyn frequency on pfm2
			if (comboBoxThatHasChanged->getSelectedId() == 9990) {
				lfoFrequency[k]->setEnabled(true);
				// Force sending new value
				float value = (float)lfoFrequency[k]->getValue();
				lfoFrequency[k]->setValue(99.9f);
				lfoFrequency[k]->setValue(value);
			}
			else {
				lfoFrequency[k]->setEnabled(false);
			}
		}
		if (comboBoxThatHasChanged == lfoKsynOnOff[k].get()) {
			if (lfoKsynOnOff[k]->getSelectedId() == 2) {
				lfoKSync[k]->setEnabled(true);
				// Refresh Ksyn frequency on pfm2
				float value = (float)lfoKSync[k]->getValue();
				lfoKSync[k]->setValue(.0f);
				lfoKSync[k]->setValue(value);
			}
			else {
				lfoKSync[k]->setEnabled(false);
			}
		}
	}
	for (int k = 0; k < NUMBER_OF_STEP_SEQ; k++) {
		if (comboBoxThatHasChanged == stepSeqExtMidiSync[k].get()) {
			if (comboBoxThatHasChanged->getSelectedId() == 240) {
				stepSeqBPM[k]->setEnabled(true);
				float value = (float)stepSeqBPM[k]->getValue();
				stepSeqBPM[k]->setValue(10.0f);
				stepSeqBPM[k]->setValue(value);
			}
			else {
				stepSeqBPM[k]->setEnabled(false);
			}
		}
	}

}



void PanelModulation::buildParameters() {
	for (int k = 0; k < NUMBER_OF_MATRIX_ROW; k++) {
		updateComboFromParameter(matrixSource[k].get());
		updateSliderFromParameter(matrixMultipler[k].get());
        updateComboFromParameter(matrixDestination1[k].get());
		updateComboFromParameter(matrixDestination2[k].get());
	}
	for (int k = 0; k < NUMBER_OF_LFO; k++) {
		updateComboFromParameter(lfoShape[k].get());
		updateComboFromParameter(lfoExtMidiSync[k].get());
		updateSliderFromParameter(lfoPhase[k].get());
		updateSliderFromParameter(lfoFrequency[k].get());
		updateSliderFromParameter(lfoBias[k].get());
		updateComboFromParameter(lfoKsynOnOff[k].get());
		updateSliderFromParameter(lfoKSync[k].get());
	}

	updateComboFromParameter(enveloppeFree2Loop.get());

	for (int k = 0; k < NUMBER_OF_STEP_SEQ; k++) {
		updateStepSeqParameter(stepSequencer[k].get());
		updateComboFromParameter(stepSeqExtMidiSync[k].get());
		updateSliderFromParameter(stepSeqBPM[k].get());
		updateSliderFromParameter(stepSeqGate[k].get());
	}
	updateUIEnveloppe("");

	// Let listen to enveloppe
	if (!initialized) {
		enveloppeFree1->addListener((EnveloppeListener*)this);
		enveloppeFree2->addListener((EnveloppeListener*)this);
	}

	initialized = true;
}


void PanelModulation::updateUIEnveloppe(String paramName) {
	const char** pointName = enveloppeFree1->getPointSuffix();
	String pString = enveloppeFree1->getName();

	for (int p = 1; p < enveloppeFree1->getNumberOfPoints(); p++) {
		String name = pString + String(pointName[p - 1]);

		Pfm2Parameter* param = checkParamExistence(name);

		if (paramName.length() > 0 && (param == nullptr || name != String(paramName))) {
			continue;
		}

		// And let's update the value and update the UI Without sending modification !!!
		// No modification : we dont want sliderValueChanged to be called in the different panels

		if (p == 3) {
			if (! juce::approximatelyEqual(param->getValue(), enveloppeFree1->getY(p))) {
				enveloppeFree1->setY(p, param->getRealValue());
				enveloppeFree1->repaint();
			}
		}
		else {
			if (! juce::approximatelyEqual(param->getValue(), enveloppeFree1->getX(p))) {
				enveloppeFree1->setX(p, param->getRealValue());
				enveloppeFree1->repaint();
			}
		}
	}

	pointName = enveloppeFree2->getPointSuffix();
	pString = enveloppeFree2->getName();

	for (int p = 1; p < enveloppeFree2->getNumberOfPoints(); p++) {
		String name = String(pString) + String(pointName[p - 1]);

		Pfm2Parameter* param = checkParamExistence(name);

		if (paramName.length() > 0 && (param == nullptr || name != String(paramName))) {
			continue;
		}

		// And let's update the value and update the UI Without sending modification !!!
		// No modification : we dont want sliderValueChanged to be called in the different panels
		if (! juce::approximatelyEqual(param->getValue(), enveloppeFree2->getX(p))) {
			enveloppeFree2->setX(p, param->getRealValue());
			enveloppeFree2->repaint();
		}
	}
}

void PanelModulation::updateUIStepSequencer(String paramName) {
	if (paramName.startsWith("Step Seq 1")) {
		updateStepSeqParameter(stepSequencer[0].get());
	}
	else {
		updateStepSeqParameter(stepSequencer[1].get());
	}
}


bool PanelModulation::containsThisParameterAsStepSequencer(String name) {
	return (name.startsWith("Step Seq") && name.indexOf(" Step ") == 10);
}

bool PanelModulation::containsThisParameterAsEnveloppe(String name) {
	return name.startsWith("Free Env ");
}


void PanelModulation::updateSliderFromParameter_hook(Slider* slider) {
	sliderValueChanged(slider, false);
}

void PanelModulation::updateComboFromParameter_hook(ComboBox* combo) {
	comboBoxChanged(combo, false);
}

void PanelModulation::sliderDragStarted(Slider* slider) {
	AudioProcessorParameter * param = parameterMap_[slider->getName()];
	if (param != nullptr) {
		param->beginChangeGesture();
	}
}
void PanelModulation::sliderDragEnded(Slider* slider) {
	AudioProcessorParameter * param = parameterMap_[slider->getName()];
	if (param != nullptr) {
		param->endChangeGesture();
	}
}


void PanelModulation::setPfmType(int typeComboId) {

	pfmType_ = typeComboId;
	// Combo = 1 => preenfm2
	// Combo = 2 => preenfm3
	int preenfmPropertyVersion = (pfmType_ == TYPE_PREENFM3) ? PROPERTY_PREENFM3 : PROPERTY_PREENFM2;

	NameAndId* sourcesNameAndId = sourceList->getList();
	NameAndId* destNameAndId = destList->getList();

	for (int r = 0; r < NUMBER_OF_MATRIX_ROW; r++) {
		int selectedSource = matrixSource[r]->getSelectedId();
		matrixSource[r]->clear(NotificationType::dontSendNotification);
		for (int i = 0; sourcesNameAndId[i].name != ""; i++) {
			if (sourcesNameAndId[i].preenfmTarget == 0 || sourcesNameAndId[i].preenfmTarget == preenfmPropertyVersion) {
				matrixSource[r]->addItem(sourcesNameAndId[i].name, (sourcesNameAndId[i].id + 1));
			}
			if (sourcesNameAndId[i].preenfmTarget == preenfmPropertyVersion && sourcesNameAndId[i].name.startsWith("--")) {
				matrixSource[r]->setItemEnabled((sourcesNameAndId[i].id + 1), false);
			}
			matrixSource[r]->setSelectedId(selectedSource, NotificationType::dontSendNotification);

			int selectedDest1 = matrixDestination1[r]->getSelectedId();
			int selectedDest2 = matrixDestination2[r]->getSelectedId();

			matrixDestination1[r]->clear(NotificationType::dontSendNotification);
			matrixDestination2[r]->clear(NotificationType::dontSendNotification);

			for (int di = 0; destNameAndId[di].name != ""; di++) {
				if (destNameAndId[di].preenfmTarget == 0 || destNameAndId[di].preenfmTarget == preenfmPropertyVersion) {
					matrixDestination1[r]->addItem(destNameAndId[di].name, (destNameAndId[di].id + 1));
					matrixDestination2[r]->addItem(destNameAndId[di].name, (destNameAndId[di].id + 1));
				}
				if (destNameAndId[di].preenfmTarget == preenfmPropertyVersion && destNameAndId[di].name.startsWith("--")) {
					matrixDestination1[r]->setItemEnabled((destNameAndId[di].id + 1), false);
					matrixDestination2[r]->setItemEnabled((destNameAndId[di].id + 1), false);
				}
			}
			matrixDestination1[r]->setSelectedId(selectedDest1, NotificationType::dontSendNotification);
			matrixDestination2[r]->setSelectedId(selectedDest2, NotificationType::dontSendNotification);
		}
	}
}




//==============================================================================
#if 0
/*  -- Projucer information section --

    This is where the Projucer stores the metadata that describe this GUI layout, so
    make changes in here at your peril!

BEGIN_JUCER_METADATA

<JUCER_COMPONENT documentType="Component" className="PanelModulation" componentName=""
                 parentClasses="public Component, public Button::Listener, public Slider::Listener, public ComboBox::Listener, public PanelOfComponents"
                 constructorParams="" variableInitialisers="" snapPixels="8" snapActive="1"
                 snapShown="1" overlayOpacity="0.330" fixedSize="0" initialWidth="900"
                 initialHeight="700">
  <BACKGROUND backgroundColour="62934">
    <RECT pos="55% 2 44.071% 182M" fill=" radial: 90% 25%, 60% 25%, 0=ff155163, 1=ff083543"
          hasStroke="0"/>
  </BACKGROUND>
  <GROUPCOMPONENT name="matrix group" id="f5fd2d041b369fc" memberName="matrixGroup"
                  virtualName="" explicitFocusOrder="0" pos="59.742% 0.918% 39.485% 97.913%"
                  outlinecol="ff749fad" textcol="ff749fad" title="Matrix"/>
  <GROUPCOMPONENT name="lfo group" id="25551a3d7e81232d" memberName="lfoGroup"
                  virtualName="" explicitFocusOrder="0" pos="0% 0.918% 59.056% 22.955%"
                  outlinecol="ff749fad" textcol="ff749fad" title=""/>
  <GROUPCOMPONENT name="env 1 group" id="dc02178fe3e4a3e1" memberName="env1Group"
                  virtualName="" explicitFocusOrder="0" pos="0% 24.374% 59.056% 18.531%"
                  outlinecol="ff749fad" textcol="ff749fad" title="Free Enveloppe 1"/>
  <GROUPCOMPONENT name="env 2 group" id="c35474bb62378ab6" memberName="env2Group"
                  virtualName="" explicitFocusOrder="0" pos="0% 42.988% 59.056% 18.531%"
                  outlinecol="ff749fad" textcol="ff749fad" title="Free Enveloppe 2"/>
  <GROUPCOMPONENT name="step sequencer group" id="edf809d50c7eeefc" memberName="stepSeqGroup"
                  virtualName="" explicitFocusOrder="0" pos="0% 61.018% 59.056% 38.063%"
                  outlinecol="ff749fad" textcol="ff749fad" title=""/>
</JUCER_COMPONENT>

END_JUCER_METADATA
*/
#endif



