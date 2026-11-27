/*
* Copyright 2021 Xavier Hosxe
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


#include "ReorderingComponent.h"
#include "pfmPreset.h"


enum {
	PREEN_TYPE_PFM2 = 1,
	PREEN_TYPE_PFM3 = 2
};

// Preset component

PresetComponent::PresetComponent(ReorderingComponent* parent, int n, String name) : Component(name) {
	dragging_ = false;
	dragTarget_ = false;

	presetName_ = name;
	// Usefull to clean up so old patch
	//if (presetName_.endsWith("MB")) {
	//	presetName_ = presetName_.substring(0, presetName_.length() - 2);
	//}
	//presetName_ = presetName_.replace("_", " ").trim();
	//presetNameModified_ = true;
	presetNameModified_ = false;

	newPosition_ = n;
	oldPosition_ = n;
	swapName_ = "";
	parent_ = parent;
	selected_ = false;
}

PresetComponent::~PresetComponent() {
};

void PresetComponent::paint(Graphics& g) {
	int x = 3, y = 3, width = proportionOfWidth(1.0f) - 6, height = proportionOfHeight(1.0f) - 6;
	if (swapName_.length() > 0) {
		g.setColour(Colours::lightgreen.brighter());
		g.fillRoundedRectangle(Rectangle<float>(x, y, width, height), 5.0f);

		g.setColour(Colours::black);
		g.drawText(String(newPosition_), x, y, width, height / 2 - 2, Justification::centredBottom);

		g.setColour(Colours::black);
		g.drawText(swapName_, x, y + height / 2 - 2, width, height / 2 + 2, Justification::centredTop);
	}
	else {
		g.setColour(Colour(0xff125368));
		g.fillRect(x, y, width, height);

		g.setColour(Colours::grey);	
		g.drawText(String(newPosition_), x, y, width, height / 2 - 2, Justification::centredBottom);
		//		
		g.setColour(Colours::white);
		g.drawText(presetName_, x, y + height / 2 - 2, width, height / 2 + 2, Justification::centredTop);
	}
}



void PresetComponent::itemDragEnter(const SourceDetails& dragSourceDetails) {
	dragTarget_ = true;
	PresetComponent* sourceComponent = dynamic_cast<PresetComponent*>(dragSourceDetails.sourceComponent.get());
	if (sourceComponent != NULL) {
		swapName_ = dragSourceDetails.sourceComponent->getName();
		sourceComponent->setSwapName(presetName_);
		sourceComponent->repaint();
		repaint();
	}
}

void PresetComponent::itemDragExit(const SourceDetails& dragSourceDetails) {
	dragTarget_ = false;
	PresetComponent* sourceComponent = dynamic_cast<PresetComponent*>(dragSourceDetails.sourceComponent.get());
	if (sourceComponent != NULL) {
		setClearSwapName();
		sourceComponent->setClearSwapName();
		sourceComponent->repaint();
		repaint();
	}
}

void PresetComponent::itemDropped(const SourceDetails& dragSourceDetails) {
	dragTarget_ = false;
	PresetComponent* sourceComponent = dynamic_cast<PresetComponent*>(dragSourceDetails.sourceComponent.get());
	if (sourceComponent != NULL) {
		// Swap order and repaint
		parent_->setNewPosition(getNewPosition(), sourceComponent->getOldPosition());
		parent_->setNewPosition(sourceComponent->getNewPosition(), getOldPosition());
		// Swap PresetComponent number
		int myNumber = newPosition_;
		setNewPosition(sourceComponent->getNewPosition());
		sourceComponent->setNewPosition(myNumber);
		// Clear swap name to display real name
		setClearSwapName();
		sourceComponent->setClearSwapName();
	}
}


bool PresetComponent::isInterestedInDragSource(const SourceDetails& dragSourceDetails) {
	PresetComponent* sourceComponent = dynamic_cast<PresetComponent*>(dragSourceDetails.sourceComponent.get());
	if (sourceComponent != NULL) {
		return sourceComponent->getNewPosition() != newPosition_;
	}
	return false;
}


void PresetComponent::mouseDoubleClick(const MouseEvent&)  {

	ReorderingComponent::confirmNameAsync("Rename preset",
		"New name for '" + presetName_ + "'", presetName_, 12, false, 0,
		[safeThis = Component::SafePointer<PresetComponent>(this)](const String& newName, int)
		{
			if (safeThis == nullptr || newName.isEmpty())
				return;

			safeThis->presetName_ = newName;
			safeThis->presetNameModified_ = true;
			safeThis->repaint();
		});
}

// ReorderingComponent


ReorderingComponent::ReorderingComponent(String folderPath, String bankFileName, MemoryBlock& bankMem) {
	setWantsKeyboardFocus(true);
	addKeyListener(this);

	bankFileName_ = bankFileName;
	folderPath_ = folderPath;
	bankMem_ = new MemoryBlock(bankMem);

	okButton_ = std::make_unique<TextButton>("Save Bank");
	okButton_->addListener(this);
	addAndMakeVisible(*okButton_);

	cancelButton_ = std::make_unique<TextButton>("Cancel");
	cancelButton_->addListener(this);
	addAndMakeVisible(*cancelButton_);

	for (int p = 0; p < 128; p++) {
		FlashSynthParams* paramSource = (FlashSynthParams*)((char*)bankMem.getData() + 1024 * p);
		order_[p] = p;

		paramSource->presetName[12] = '\0';

		preset_[p] = std::make_unique<PresetComponent>(this, p, paramSource->presetName);
		addAndMakeVisible(*preset_[p]);
	}
	setSize(900, 700);
	dragging_ = false;
}

ReorderingComponent::~ReorderingComponent() {
	delete bankMem_;
}

void ReorderingComponent::paint(Graphics& g) {
	int width = proportionOfWidth(1.0f);
	if (dragging_) {
		g.setColour(Colours::lightgreen.brighter());
		g.drawText("Drop this preset at its new position", 0, 0, width, 25, Justification::centred);
	}
	else {
		g.setColour(Colours::lightgrey.brighter());
		g.drawText("Drag and drop to change positions / Double click to rename", 0, 0, width, 25, Justification::centred);
	}
}

void ReorderingComponent::resized() {
	cancelButton_->setBounds(proportionOfWidth(0.5) - 110, proportionOfHeight(1.0) - 35, 100, 30);
	okButton_->setBounds(proportionOfWidth(0.5) + 10, proportionOfHeight(1.0) - 35, 100, 30);

	float height = (proportionOfHeight(1.0) - 40.0f - 25.0f) / 16.0f;
	float width = proportionOfWidth(1.0) / 8.0f;

	for (int col = 0; col < 8; col++) {
		for (int row = 0; row < 16; row++) {
			int p = order_[col * 16 + row];
			preset_[p]->setBounds(width * col, 25.0f + height * row, width, height);
		}
	}
}

void ReorderingComponent::buttonClicked(Button* buttonThatWasClicked) {
	if (buttonThatWasClicked == cancelButton_.get()) {
		delete getParentComponent();
	}
	else if (buttonThatWasClicked == okButton_.get()) {

		// 
		// Confirm Name : 
		// First find an non existing name
		// Ask user to confirm
		int cpt = 0;
		String bankName;
		bool nameExists = false;
		String bankFullName;

		do {
			bankName = bankFileName_ + (cpt == 0 ? "" : ("_" + String(cpt)));
			bankFullName = folderPath_ + File::getSeparatorString() + bankName + ".bnk";
			File bankTest(bankFullName);
			nameExists = bankTest.exists();
			cpt++;
		} while (nameExists);

		promptForBankName(bankName, PREEN_TYPE_PFM2);
	}
}

void ReorderingComponent::promptForBankName(String defaultName, int pfmType) {
	confirmNameAsync("Create new bank", "Enter bank name", defaultName, 20, true, pfmType,
		[safeThis = Component::SafePointer<ReorderingComponent>(this)](const String& newName, int newPfmType)
		{
			if (safeThis == nullptr || newName.isEmpty())
				return;

			String bankFullName = safeThis->folderPath_ + File::getSeparatorString() + newName + ".bnk";
			File bankTest(bankFullName);

			if (bankTest.exists()) {
				AlertWindow::showAsync(MessageBoxOptions()
						.withIconType(AlertWindow::WarningIcon)
						.withTitle("Bad name : " + newName)
						.withMessage("A bank with same name already exists.")
						.withButton("OK", 1),
					[safeThis, newName, newPfmType](int)
					{
						if (safeThis != nullptr)
							safeThis->promptForBankName(newName, newPfmType);
					});
				return;
			}

			safeThis->finishCreateBank(bankFullName, newPfmType);
		});
}

void ReorderingComponent::finishCreateBank(const String& bankFullName, int pfmType) {
	// Reorder + modify some parameters depending on pfm2/pfm3 selected
	MemoryBlock newOrder;

	for (int p = 0; p < 128; p++) {
		polishPreset(p, pfmType);
		newOrder.append(((char*)bankMem_->getData() + 1024 * order_[p]), 1024);
	}

	File bankFile(bankFullName);
	bankFile.create();
	bankFile.replaceWithData(newOrder.getData(), newOrder.getSize());

	AlertWindow::showMessageBoxAsync(AlertWindow::InfoIcon,
		TRANS("Bank file Created"),
		TRANS("A bank file has been created here \r\n") +
		bankFullName);

	delete getParentComponent();
}

bool ReorderingComponent::keyPressed(const juce::KeyPress& key, juce::Component*) {
	if (key == KeyPress::returnKey) {
		// simulate OK button
		buttonClicked(okButton_.get());
		return true;
	}
	return false;
}


void ReorderingComponent::dragOperationStarted(const DragAndDropTarget::SourceDetails&) {
	dragging_ = true;
	repaint();

}
void ReorderingComponent::dragOperationEnded(const DragAndDropTarget::SourceDetails&) {
	dragging_ = false;
	repaint();
}


void ReorderingComponent::confirmNameAsync(String title, String text, String previousName, int maxLength,
	bool askPfmType, int initialPfmType, std::function<void(const String&, int)> onResult) {
	auto* window = new AlertWindow(title,
		text,
		AlertWindow::QuestionIcon);

	window->setSize(600, 400);

	window->addTextEditor("NewName", previousName);
	auto* inputFilter = new TextEditor::LengthAndCharacterRestriction(maxLength, String(""));
	window->getTextEditor("NewName")->setInputFilter(inputFilter, true);
	window->getTextEditor("NewName")->setColour(TextEditor::highlightColourId, Colours::orange);
	window->getTextEditor("NewName")->setColour(TextEditor::backgroundColourId, Colours::darkgrey);

	if (askPfmType) {
		window->addComboBox("pfmType", StringArray({ "preenfm 2", "preenfm 3" }), "Preenfm target");
		window->getComboBoxComponent("pfmType")->setSelectedId(initialPfmType);
	}

	window->addButton("Cancel", 1);
	window->addButton("OK", 2, KeyPress(KeyPress::returnKey, 0, 0));

	window->enterModalState(true, ModalCallbackFunction::create(
		[window, askPfmType, onResult](int result)
		{
			if (result != 2) {
				onResult(String(), 0);
				return;
			}

			String newName = window->getTextEditor("NewName")->getText().trim();
			int pfmType = askPfmType ? window->getComboBoxComponent("pfmType")->getSelectedId() : 0;

			if (newName.isEmpty()) {
				AlertWindow::showMessageBoxAsync(AlertWindow::WarningIcon,
					"Bad name",
					"Name cannot be empty");
				onResult(String(), pfmType);
			}
			else {
				onResult(newName, pfmType);
			}
		}), true);
}



void ReorderingComponent::polishPreset(int p, int pfmType) {
	FlashSynthParams* paramSource = (FlashSynthParams*)((char*)bankMem_->getData() + 1024 * p);
	if (preset_[p]->isPresetNameModified()) {

		char* newName = preset_[p]->getPresetName();
		int length;
		for (length = 0; length < 12 && newName[length] != '\0'; length++) {
			paramSource->presetName[length] = newName[length];
		}
		for (int c = length; c < 13; c++) {
			paramSource->presetName[c] = '\0';
		}
	}

	
	uint32_t version = (uint32_t)(paramSource->engine2.patchVersion + .1f);

	// engin2.version
	// pfm2 version : 0,2,4,6 etc...
	//    0 = legacy one
	//    2 = with unisons ! (not yet implemented)
	// pfm3 version : 1,3,5
	//    1 = current one

	// if pfm3 selected and preset is a pfm2 one
	// Convert pfm2 TO pfm3
	if (pfmType == PREEN_TYPE_PFM3 && (version & 0x1) == 0) {
		// Set pfm3 version
		paramSource->engine2.patchVersion = 1.0f;

		// in pfm2 bank playMode was the number of voice
		// More than one voice => poly
		if (paramSource->engine1.e1pfm2_voices > 1.0f) {
			// If old pfm2 preset we use POLY
			// New version can contain UNISON so we keep it
			if (version == 0) {
				paramSource->engine1.e1pfm3_playMode = PLAY_MODE_POLY;
			}
		}
		else {
			paramSource->engine1.e1pfm3_playMode = PLAY_MODE_MONO;
		}

		// Old preset, we set unisonSpread and unisonDetune different from 0
		if (version == 0) {
			paramSource->engine2.unisonSpread = 0.5f;
			paramSource->engine2.unisonDetune = 0.12f;
		}

		// Map glide speed to new glideSpeed and glideType

		if (paramSource->engine1.glideSpeed > 0.0f) {
			paramSource->engine2.e2Pfm3_GlideType = GLIDE_TYPE_OVERLAP;
		}
		else {
			paramSource->engine2.e2Pfm3_GlideType = GLIDE_TYPE_OFF;
		}
	}

	// Selected pfm2 for a pfm3 preset
	// pfm2 : playMode is number of voice
	if (pfmType == PREEN_TYPE_PFM2 && (version & 0x1) == 1) {
		// Set pfm2 version
		paramSource->engine2.patchVersion = 2.0f;

		// Fixe poly Mono depending on pfm3Version :
		// map to new parameters
		// in pfm2 bank playMode was the number of voice
		// poly => 3 voices
		// Mono and unison => 1 voice
		if (juce::approximatelyEqual(paramSource->engine1.e1pfm2_voices, 1.0f)) {
			paramSource->engine1.e1pfm3_playMode = 3.0f;
		}
		else {
			paramSource->engine1.e1pfm3_playMode = 1.0f;
		}
	}
}
