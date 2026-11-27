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

#ifndef PREENLOOKANDFEEL_H_INCLUDED
#define PREENLOOKANDFEEL_H_INCLUDED

#include "JuceHeader.h"

class preenfmLookAndFeel : public LookAndFeel_V4 {
public:
	preenfmLookAndFeel();
	void drawRotarySlider(Graphics& g, int x, int y, int width, int height, float sliderPos,
		float rotaryStartAngle, float rotaryEndAngle, Slider& slider) override;

	void drawLinearSlider(Graphics& g, int x, int y, int width, int height,
		float sliderPos,
		float minSliderPos,
		float maxSliderPos,
		const Slider::SliderStyle style, Slider& slider) override;

	void drawComboBox(Graphics& g, int width, int height, bool,
		int, int, int, int, ComboBox& box) override;


	Font getComboBoxFont(ComboBox& box) override;
	void positionComboBoxText(ComboBox& box, Label& label) override;

	Label* createSliderTextBox(Slider& slider) override;

	TypefaceMetricsKind getDefaultMetricsKind() const override;
	Font getLabelFont(Label& label) override;
	Font getTextButtonFont(TextButton&, int buttonHeight) override;
	Font getPopupMenuFont() override;
	Font getMenuBarFont(MenuBarComponent&, int itemIndex, const String& itemText) override;
	Font getTabButtonFont(TabBarButton&, float height) override;



private:
	static constexpr float fontScale = 1.25f;
	static Font withLegacyMetrics(const Font& font);


};



#endif  // PREENLOOKANDFEEL_H_INCLUDED
