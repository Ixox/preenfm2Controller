#pragma once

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
#include "PanelOfComponents.h"






//==============================================================================
/**
	An auto-generated component, created by the Introjucer.

	Describe your class and how it works here!
*/
class PanelArpAndFilter  : public Component,
                           public PanelOfComponents,
                           public Slider::Listener,
                           public ComboBox::Listener
{
public:
    //==============================================================================
    PanelArpAndFilter ();
    ~PanelArpAndFilter() override;

    //==============================================================================
	void arpIsNow(bool arpOn, bool enableBPM);
	void filterIsNow(bool paramOn1, bool paramOn2);
	void setMidiBuffer(MidiBuffer& eventsToAdd) { this->eventsToAdd_ = &eventsToAdd; }
    void buildParameters() override;
	void comboBoxChanged(ComboBox* comboBoxThatHasChanged, bool fromPluginUI);
	void sliderValueChanged(Slider* sliderThatWasMoved, bool fromPluginUI);
	void updateComboFromParameter_hook(ComboBox* combo) override;
	void updateSliderFromParameter_hook(Slider* slider) override;
	void sliderDragStarted(Slider* slider)	override;
	void sliderDragEnded(Slider* slider) override;

    void paint (Graphics& g) override;
    void resized() override;
    void sliderValueChanged (Slider* sliderThatWasMoved) override;
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged) override;



private:
	MidiBuffer* eventsToAdd_;

	std::unique_ptr<GroupComponent> noteGroupComponent_[2];
	std::unique_ptr<Label> noteBeforeLabel_[2];
	std::unique_ptr<ComboBox> noteBefore_[2];
	std::unique_ptr<Label> noteBreakLabel_[2];
	std::unique_ptr<Slider> noteBreak_[2];
	std::unique_ptr<Label> noteAfterLabel_[2];
	std::unique_ptr<ComboBox> noteAfter_[2];



    //==============================================================================
    std::unique_ptr<GroupComponent> arpGroupComponent_;
    std::unique_ptr<Slider> arpBPM_;
    std::unique_ptr<Label> arpBPMLabel_;
    std::unique_ptr<Label> arpDirectionLabel_;
    std::unique_ptr<Label> arpOctaveLabel_;
    std::unique_ptr<Label> arpPatternLabel_;
    std::unique_ptr<Label> arpDivisionLabel_;
    std::unique_ptr<Label> arpDurationLabel_;
    std::unique_ptr<Label> arpLatchLabel_;
    std::unique_ptr<ComboBox> arpDirectionCombo_;
    std::unique_ptr<Slider> arpOctavleSlider_;
    std::unique_ptr<ComboBox> arpPatternCombo_;
    std::unique_ptr<ComboBox> arpDivisionCombo_;
    std::unique_ptr<ComboBox> arpDurationCombo_;
    std::unique_ptr<ComboBox> arpLatchCombo_;
    std::unique_ptr<GroupComponent> filterGroupComponent_;
    std::unique_ptr<Label> filterParam1Label_;
    std::unique_ptr<Slider> filterParam1Slider_;
    std::unique_ptr<Label> filterParam2Label_;
    std::unique_ptr<Slider> filterParam2Slider_;
    std::unique_ptr<Label> filterGainLabel_;
    std::unique_ptr<Slider> filterGainSlider_;
    std::unique_ptr<ComboBox> arpClockComboBox_;
    std::unique_ptr<Label> clockLabel_;
    std::unique_ptr<ComboBox> filterComboBox_;


    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PanelArpAndFilter)
};


