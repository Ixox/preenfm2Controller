/*
* Copyright 2014 Xavier Hosxe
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
#include "../PluginProcessor.h"
#include "PanelEngine.h"
#include "PanelModulation.h"
#include "PanelArpAndFilter.h"

#include "MainTabs.h"



//==============================================================================
MainTabs::MainTabs ()
{

    tabbedComponent_.reset (new TabbedComponent (TabbedButtonBar::TabsAtTop));
    addAndMakeVisible (tabbedComponent_.get());
    tabbedComponent_->setTabBarDepth (30);
    tabbedComponent_->addTab (TRANS("Engine"), Colour (0xff083543), new PanelEngine(), true);
    tabbedComponent_->addTab (TRANS("Modulation"), Colour (0xff083543), new PanelModulation(), true);
    tabbedComponent_->addTab (TRANS("Arp & Filter"), Colour (0xff083543), new PanelArpAndFilter(), true);
    tabbedComponent_->setCurrentTabIndex (0);

    pullButton_.reset (new TextButton ("pull button"));
    addAndMakeVisible (pullButton_.get());
    pullButton_->setTooltip (TRANS("Pull all parameters from the preenfm2 to this plugin"));
    pullButton_->setButtonText (TRANS("Pull"));
    pullButton_->addListener (this);

    presetNameLabel_.reset (new Label ("preset name label",
                                      TRANS("preset_89ABC")));
    addAndMakeVisible (presetNameLabel_.get());
    presetNameLabel_->setTooltip (TRANS("Click to edit"));
    presetNameLabel_->setFont (Font (FontOptions (20.00f, Font::plain)).withTypefaceStyle ("Bold"));
    presetNameLabel_->setJustificationType (Justification::centredLeft);
    presetNameLabel_->setEditable (true, true, false);
    presetNameLabel_->setColour (Label::textColourId, Colours::aliceblue);
    presetNameLabel_->setColour (TextEditor::textColourId, Colours::aliceblue);
    presetNameLabel_->setColour (TextEditor::backgroundColourId, Colour (0x00000000));
    presetNameLabel_->setColour (TextEditor::highlightColourId, Colours::coral);
    presetNameLabel_->addListener (this);

    presetNameLabel_->setBounds (366, 8, 183, 24);

    pushButton_.reset (new TextButton ("push button"));
    addAndMakeVisible (pushButton_.get());
    pushButton_->setTooltip (TRANS("Push all parameters from plugin to preenfm2"));
    pushButton_->setButtonText (TRANS("Push"));
    pushButton_->addListener (this);

    midiChannelCombo_.reset (new ComboBox ("Midi Channel"));
    addAndMakeVisible (midiChannelCombo_.get());
    midiChannelCombo_->setTooltip (TRANS("Midi Channel"));
    midiChannelCombo_->setEditableText (false);
    midiChannelCombo_->setJustificationType (Justification::centred);
    midiChannelCombo_->setTextWhenNothingSelected (TRANS("1"));
    midiChannelCombo_->setTextWhenNoChoicesAvailable (TRANS("1"));
    midiChannelCombo_->addItem (TRANS("1"), 1);
    midiChannelCombo_->addItem (TRANS("2"), 2);
    midiChannelCombo_->addItem (TRANS("3"), 3);
    midiChannelCombo_->addItem (TRANS("4"), 4);
    midiChannelCombo_->addItem (TRANS("5"), 5);
    midiChannelCombo_->addItem (TRANS("6"), 6);
    midiChannelCombo_->addItem (TRANS("7"), 7);
    midiChannelCombo_->addItem (TRANS("8"), 8);
    midiChannelCombo_->addItem (TRANS("9"), 9);
    midiChannelCombo_->addItem (TRANS("10"), 10);
    midiChannelCombo_->addItem (TRANS("11"), 11);
    midiChannelCombo_->addItem (TRANS("12"), 12);
    midiChannelCombo_->addItem (TRANS("13"), 13);
    midiChannelCombo_->addItem (TRANS("14"), 14);
    midiChannelCombo_->addItem (TRANS("15"), 15);
    midiChannelCombo_->addItem (TRANS("16"), 16);
    midiChannelCombo_->addSeparator();
    midiChannelCombo_->addListener (this);

    deviceButton_.reset (new TextButton ("Device Button"));
    addAndMakeVisible (deviceButton_.get());
    deviceButton_->setButtonText (TRANS("Midi"));
    deviceButton_->addListener (this);
    deviceButton_->setColour (TextButton::buttonColourId, Colour (0x005c5da4));
    deviceButton_->setColour (TextButton::buttonOnColourId, Colours::black);

    versionButton_.reset (new HyperlinkButton (TRANS("v?.?.?"),
                                              URL ("https://github.com/Ixox/preenfm2Controller")));
    addAndMakeVisible (versionButton_.get());
    versionButton_->setTooltip (TRANS("https://github.com/Ixox/preenfm2Controller"));
    versionButton_->setButtonText (TRANS("v?.?.?"));
    versionButton_->setColour (HyperlinkButton::textColourId, Colours::beige);

    pfmTypeCombo_.reset (new ComboBox ("pfm Type"));
    addAndMakeVisible (pfmTypeCombo_.get());
    pfmTypeCombo_->setTooltip (TRANS("preenfm type"));
    pfmTypeCombo_->setEditableText (false);
    pfmTypeCombo_->setJustificationType (Justification::centred);
    pfmTypeCombo_->setTextWhenNothingSelected (TRANS("pfm2"));
    pfmTypeCombo_->setTextWhenNoChoicesAvailable (TRANS("pfm2"));
    pfmTypeCombo_->addItem (TRANS("pfm2"), 1);
    pfmTypeCombo_->addItem (TRANS("pfm3"), 2);
    pfmTypeCombo_->addListener (this);

    pfmTypeCombo_->setBounds (276, 8, 80, 24);


    // Black background
    pfmTypeCombo_->setColour(ComboBox::backgroundColourId, Colours::black);
    pfmTypeCombo_->setColour(ComboBox::textColourId, Colours::aqua);
    pfmTypeCombo_->setSelectedId(2);
    midiChannelCombo_->setColour(ComboBox::backgroundColourId, Colours::black);

	midiChannelCombo_->setSelectedId(1);
    pfmTypeCombo_->setSelectedId(1);
    versionButton_->setButtonText(String("v") + ProjectInfo::versionString);

    setSize (900, 710);


	panelEngine_ = ((PanelEngine*)tabbedComponent_->getTabContentComponent(0));
	panelModulation_ = ((PanelModulation*)tabbedComponent_->getTabContentComponent(1));
	panelArpAndFilter_ = ((PanelArpAndFilter*)tabbedComponent_->getTabContentComponent(2));
	currentMidiChannel_ = 1;
	// SET null !
}

MainTabs::~MainTabs()
{

    tabbedComponent_ = nullptr;
    pullButton_ = nullptr;
    presetNameLabel_ = nullptr;
    pushButton_ = nullptr;
    midiChannelCombo_ = nullptr;
    deviceButton_ = nullptr;
    versionButton_ = nullptr;
    pfmTypeCombo_ = nullptr;


}

//==============================================================================
void MainTabs::paint (Graphics& g)
{

    g.fillAll (Colour (0xff0b232a));

}

void MainTabs::resized()
{

    tabbedComponent_->setBounds (0, 10, getWidth() - 0, getHeight() - 0);
    pullButton_->setBounds (getWidth() - 116, 8, 55, 24);
    pushButton_->setBounds (getWidth() - 184, 8, 55, 24);
    midiChannelCombo_->setBounds (getWidth() - 254, 8, 55, 24);
    deviceButton_->setBounds (getWidth() - 330, 6, 67, 28);
    versionButton_->setBounds (getWidth() - 60, 9, 56, 20);
}

void MainTabs::buttonClicked (Button* buttonThatWasClicked)
{

    if (buttonThatWasClicked == pullButton_.get())
    {
		Pfm2AudioProcessor* pfm2Processor = dynamic_cast<Pfm2AudioProcessor*>(audioProcessor_);
		if (pfm2Processor) {
			pfm2Processor->pullAll();
		}
    }
    else if (buttonThatWasClicked == pushButton_.get())
    {
		Pfm2AudioProcessor* pfm2Processor = dynamic_cast<Pfm2AudioProcessor*>(audioProcessor_);
		if (pfm2Processor) {
			pfm2Processor->pushAll();
		}
    }
    else if (buttonThatWasClicked == deviceButton_.get())
    {
		Pfm2AudioProcessor* pfm2Processor = dynamic_cast<Pfm2AudioProcessor*>(audioProcessor_);
		if (pfm2Processor) {
			pfm2Processor->choseNewMidiDevice();
		}
    }

}

void MainTabs::labelTextChanged (Label* labelThatHasChanged)
{

    if (labelThatHasChanged == presetNameLabel_.get())
    {
		Pfm2AudioProcessor* pfm2Processor = dynamic_cast<Pfm2AudioProcessor*>(audioProcessor_);
		if (pfm2Processor) {
			pfm2Processor->setPresetName(presetNameLabel_->getText());
			pfm2Processor->sendPresetNameToDevice();
		}

    }

}

void MainTabs::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{

    if (comboBoxThatHasChanged == midiChannelCombo_.get())
    {

		Pfm2Parameter* param = getParameterFromName("Midi Channel");

		if (currentMidiChannel_ != midiChannelCombo_->getSelectedId()) {
			currentMidiChannel_ = midiChannelCombo_->getSelectedId();
			param->setRealValue((float)currentMidiChannel_);
		}

    }
    else if (comboBoxThatHasChanged == pfmTypeCombo_.get())
    {
        pfmType_ = pfmTypeCombo_->getSelectedId();
        Pfm2Parameter* param = getParameterFromName("pfm Type");
        param->setRealValue((float)pfmType_);

        panelEngine_->setPfmType(pfmTypeCombo_->getSelectedId());
        panelEngine_->resized();
        panelEngine_->repaint();
        panelModulation_->setPfmType(pfmTypeCombo_->getSelectedId());
        panelModulation_->resized();
        panelModulation_->repaint();
        panelArpAndFilter_->setPfmType(pfmTypeCombo_->getSelectedId());
        panelArpAndFilter_->resized();
        panelArpAndFilter_->repaint();


    }

}




Pfm2Parameter* MainTabs::getParameterFromName(String name) {
	const Array<AudioProcessorParameter *> parameters = audioProcessor_->getParameters();
	for (int p = 0; p < parameters.size(); p++) {
		Pfm2Parameter* midiFP = (Pfm2Parameter*)parameters[p];
		if (midiFP->getName() == name) {
			return midiFP;
		}
	}
	return nullptr;
}


void MainTabs::buildParameters(AudioProcessor *audioProcessor) {
	this->audioProcessor_ = audioProcessor;

	panelEngine_->setParameterSet(audioProcessor);
	panelEngine_->buildParameters();

	panelModulation_->setParameterSet(audioProcessor);
	panelModulation_->buildParameters();

	panelArpAndFilter_->setParameterSet(audioProcessor);
	panelArpAndFilter_->buildParameters();
}

void MainTabs::updateUI(std::unordered_set<String> &paramSet) {

    std::unordered_set<String>::const_iterator pfmTypeIt = paramSet.find("pfm Type");
    if (pfmTypeIt != paramSet.end()) {
        Pfm2Parameter* param = getParameterFromName("pfm Type");
        pfmTypeCombo_->setSelectedId((int)param->getRealValue());
    }


	std::unordered_set<String>::const_iterator midiChannel = paramSet.find("Midi Channel");
	if (midiChannel != paramSet.end()) {
		Pfm2Parameter* param = getParameterFromName("Midi Channel");
		midiChannelCombo_->setSelectedId((int)param->getRealValue());
	}

	panelEngine_->updateUI(paramSet);
	panelModulation_->updateUI(paramSet);
	panelArpAndFilter_->updateUI(paramSet);
}


void MainTabs::setPresetName(String presetName) {
	presetNameLabel_->setText(presetName, dontSendNotification);
}

void MainTabs::setPresetNamePtr(char* presetNamePtr) {
	this->presetNamePtr_ = presetNamePtr;
}

void MainTabs::setMidiChannel(int newMidiChannel) {
	midiChannelCombo_->setSelectedId(newMidiChannel);
}

void MainTabs::setPfmType(int pfmType) {
    pfmTypeCombo_->setSelectedId(pfmType);
    panelEngine_->setPfmType(pfmType);
    panelModulation_->setPfmType(pfmType);
    panelArpAndFilter_->setPfmType(pfmType);
}



//==============================================================================
#if 0
/*  -- Projucer information section --

    This is where the Projucer stores the metadata that describe this GUI layout, so
    make changes in here at your peril!

BEGIN_JUCER_METADATA

<JUCER_COMPONENT documentType="Component" className="MainTabs" componentName=""
                 parentClasses="public Component" constructorParams="" variableInitialisers=""
                 snapPixels="8" snapActive="0" snapShown="1" overlayOpacity="0.330"
                 fixedSize="0" initialWidth="900" initialHeight="710">
  <BACKGROUND backgroundColour="ff0b232a"/>
  <TABBEDCOMPONENT name="new tabbed component" id="f175981f6c34a740" memberName="tabbedComponent_"
                   virtualName="TabbedComponent" explicitFocusOrder="0" pos="0 10 0M 0M"
                   orientation="top" tabBarDepth="30" initialTab="0">
    <TAB name="Engine" colour="ff083543" useJucerComp="0" contentClassName="PanelEngine"
         constructorParams="" jucerComponentFile=""/>
    <TAB name="Modulation" colour="ff083543" useJucerComp="0" contentClassName="PanelModulation"
         constructorParams="" jucerComponentFile=""/>
    <TAB name="Arp &amp; Filter" colour="ff083543" useJucerComp="0" contentClassName="PanelArpAndFilter"
         constructorParams="" jucerComponentFile=""/>
  </TABBEDCOMPONENT>
  <TEXTBUTTON name="pull button" id="9da85c0691256028" memberName="pullButton_"
              virtualName="" explicitFocusOrder="0" pos="116R 8 55 24" tooltip="Pull all parameters from the preenfm2 to this plugin"
              buttonText="Pull" connectedEdges="0" needsCallback="1" radioGroupId="0"/>
  <LABEL name="preset name label" id="4201f054ae2edbe" memberName="presetNameLabel_"
         virtualName="" explicitFocusOrder="0" pos="366 8 183 24" tooltip="Click to edit"
         textCol="fff0f8ff" edTextCol="fff0f8ff" edBkgCol="0" hiliteCol="ffff7f50"
         labelText="preset_89ABC" editableSingleClick="1" editableDoubleClick="1"
         focusDiscardsChanges="0" fontname="Default font" fontsize="20.0"
         kerning="0.0" bold="1" italic="0" justification="33" typefaceStyle="Bold"/>
  <TEXTBUTTON name="push button" id="52c3034a926a2609" memberName="pushButton_"
              virtualName="" explicitFocusOrder="0" pos="184R 8 55 24" tooltip="Push all parameters from plugin to preenfm2"
              buttonText="Push" connectedEdges="0" needsCallback="1" radioGroupId="0"/>
  <COMBOBOX name="Midi Channel" id="a2c1c2de24e3a5a3" memberName="midiChannelCombo_"
            virtualName="" explicitFocusOrder="0" pos="254R 8 55 24" tooltip="Midi Channel"
            editable="0" layout="36" items="1&#10;2&#10;3&#10;4&#10;5&#10;6&#10;7&#10;8&#10;9&#10;10&#10;11&#10;12&#10;13&#10;14&#10;15&#10;16&#10;"
            textWhenNonSelected="1" textWhenNoItems="1"/>
  <TEXTBUTTON name="Device Button" id="69cb4ea6d744571b" memberName="deviceButton_"
              virtualName="" explicitFocusOrder="0" pos="330R 6 67 28" bgColOff="5c5da4"
              bgColOn="ff000000" buttonText="Midi" connectedEdges="0" needsCallback="1"
              radioGroupId="0"/>
  <HYPERLINKBUTTON name="Version Button" id="9900f519cfc9db3b" memberName="versionButton_"
                   virtualName="" explicitFocusOrder="0" pos="60R 9 56 20" tooltip="https://github.com/Ixox/preenfm2Controller"
                   textCol="fff5f5dc" buttonText="v?.?.?" connectedEdges="0" needsCallback="0"
                   radioGroupId="0" url="https://github.com/Ixox/preenfm2Controller"/>
  <COMBOBOX name="pfm Type" id="22e9370428be2245" memberName="pfmTypeCombo_"
            virtualName="" explicitFocusOrder="0" pos="276 8 80 24" tooltip="preenfm type"
            editable="0" layout="36" items="pfm2&#10;pfm3" textWhenNonSelected="pfm2"
            textWhenNoItems="pfm2"/>
</JUCER_COMPONENT>

END_JUCER_METADATA
*/
#endif



