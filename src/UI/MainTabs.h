#pragma once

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
#include <unordered_set>
class Pfm2Parameter;
class PanelEngine;
class PanelModulation;
class PanelArpAndFilter;




//==============================================================================
/**
	An auto-generated component, created by the Introjucer.

	Describe your class and how it works here!
*/
class MainTabs  : public Component,
                  public Button::Listener,
                  public Label::Listener,
                  public ComboBox::Listener
{
public:
    //==============================================================================
    MainTabs ();
    ~MainTabs() override;

    //==============================================================================
	void buildParameters(AudioProcessor *audioProcessor);
	void updateUI(std::unordered_set<String> &paramSet);
	void setPresetName(String presetName);
	void setPresetNamePtr(char* presetNamePtr);
	void setMidiChannel(int newMidiChannel);
    void setPfmType(int pfmType);
	Pfm2Parameter* getParameterFromName(String name);

    void paint (Graphics& g) override;
    void resized() override;
    void buttonClicked (Button* buttonThatWasClicked) override;
    void labelTextChanged (Label* labelThatHasChanged) override;
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;



private:
	int midiInfo_;
	AudioProcessor* audioProcessor_;
	PanelEngine* panelEngine_;
	PanelModulation* panelModulation_;
	PanelArpAndFilter* panelArpAndFilter_;
	int currentMidiChannel_;
	char *presetNamePtr_;
    int pfmType_;

    //==============================================================================
    std::unique_ptr<TabbedComponent> tabbedComponent_;
    std::unique_ptr<TextButton> pullButton_;
    std::unique_ptr<Label> presetNameLabel_;
    std::unique_ptr<TextButton> pushButton_;
    std::unique_ptr<ComboBox> midiChannelCombo_;
    std::unique_ptr<TextButton> deviceButton_;
    std::unique_ptr<HyperlinkButton> versionButton_;
    std::unique_ptr<ComboBox> pfmTypeCombo_;


    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainTabs)
};


