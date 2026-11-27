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

#include "Pfm2MidiDevice.h"

#define MIDI_INPUT "midiInput"
#define MIDI_OUTPUT "midiOutput"

namespace {
	int findDeviceIndex(const Array<MidiDeviceInfo>& devices, const String& saved) {
		for (int i = 0; i < devices.size(); ++i) {
			if (devices[i].identifier == saved) {
				return i;
			}
		}
		for (int i = 0; i < devices.size(); ++i) {
			if (devices[i].name == saved) {
				return i;
			}
		}
		return -1;
	}

	String deviceDisplayName(const MidiDeviceInfo& device) {
		return device.name.isNotEmpty() ? device.name : device.identifier;
	}
}

Pfm2MidiDevice::Pfm2MidiDevice() {
	String pfm2InputDevice = "PreenFM mk2";
	String pfm2OutputDevice = "PreenFM mk2";

	PropertiesFile::Options options;
	options.commonToAllUsers = false;
	options.applicationName = ProjectInfo::projectName;
	options.osxLibrarySubFolder = "Application Support/preenfm2 Editor";
	options.filenameSuffix = ".midi.xml";
	options.storageFormat = PropertiesFile::StorageFormat::storeAsXML;

	midiPropertyFile = new PropertiesFile(options);

	if (midiPropertyFile->getFile().exists()) {
		if (midiPropertyFile->containsKey(MIDI_INPUT)) {
			pfm2InputDevice = midiPropertyFile->getValue(MIDI_INPUT);
		}

		if (midiPropertyFile->containsKey(MIDI_OUTPUT)) {
			pfm2OutputDevice = midiPropertyFile->getValue(MIDI_OUTPUT);
		}
	}

	pfm2MidiOutput = nullptr;
	pfm2MidiInput = nullptr;

	auto outputDevices = MidiOutput::getAvailableDevices();
	int outputIndex = findDeviceIndex(outputDevices, pfm2OutputDevice);
	if (outputIndex >= 0) {
		pfm2MidiOutput = MidiOutput::openDevice(outputDevices[outputIndex].identifier);
		if (pfm2MidiOutput.get() != nullptr) {
			currentMidiOutputDevice = outputDevices[outputIndex].identifier;
		}
	}

	auto inputDevices = MidiInput::getAvailableDevices();
	int inputIndex = findDeviceIndex(inputDevices, pfm2InputDevice);
	if (inputIndex >= 0) {
		pfm2MidiInput = MidiInput::openDevice(inputDevices[inputIndex].identifier, this);
		if (pfm2MidiInput.get() != nullptr) {
			pfm2MidiInput->start();
			currentMidiInputDevice = inputDevices[inputIndex].identifier;
		}
	}
}

Pfm2MidiDevice::~Pfm2MidiDevice() {
	resetDevices();
	delete midiPropertyFile;
}

void Pfm2MidiDevice::resetDevices() {

	if (pfm2MidiInput) {
		pfm2MidiInput->stop();
		pfm2MidiInput.reset();
	}
	if (pfm2MidiOutput) {
		pfm2MidiOutput.reset();
	}
}


void Pfm2MidiDevice::sendBlockOfMessagesNow(MidiBuffer& midiBuffer) {
	if (pfm2MidiOutput != nullptr && pfm2MidiInput != nullptr) {
		pfm2MidiOutput->sendBlockOfMessagesNow(midiBuffer);
	}
	else {
		choseNewDevices();
	}
}


void Pfm2MidiDevice::forceChoseNewDevices() {
	showErrorMEssage = true;
	choseNewDevices();
}

void Pfm2MidiDevice::choseNewDevices() {
	if (!MessageManager::getInstance()->isThisTheMessageThread()) {
		MessageManager::callAsync([this] { choseNewDevices(); });
		return;
	}

	if (!showErrorMEssage || deviceDialogOpen) {
		return;
	}

	showErrorMEssage = false;
	showDeviceDialog();
}

void Pfm2MidiDevice::showDeviceDialog() {
	deviceDialogOpen = true;

	auto* midiWindow = new AlertWindow("Where is your preenfm ?",
		"",
		AlertWindow::QuestionIcon);

	auto inputDevices = MidiInput::getAvailableDevices();
	StringArray devicesFrom;
	devicesFrom.add("<Select>");
	for (int i = 0; i < inputDevices.size(); ++i) {
		devicesFrom.add(deviceDisplayName(inputDevices[i]));
	}
	midiWindow->addComboBox("From", devicesFrom, "Input from preenfm");
	int currentInput = findDeviceIndex(inputDevices, currentMidiInputDevice);
	if (currentInput > -1) {
		midiWindow->getComboBoxComponent("From")->setSelectedId(currentInput + 2);
	}

	auto outputDevices = MidiOutput::getAvailableDevices();
	StringArray devicesTo;
	devicesTo.add("<Select>");
	for (int i = 0; i < outputDevices.size(); ++i) {
		devicesTo.add(deviceDisplayName(outputDevices[i]));
	}
	midiWindow->addComboBox("To", devicesTo, "Output to preenfm");
	int currentOutput = findDeviceIndex(outputDevices, currentMidiOutputDevice);
	if (currentOutput > -1) {
		midiWindow->getComboBoxComponent("To")->setSelectedId(currentOutput + 2);
	}

	midiWindow->addButton("Cancel", 0);
	midiWindow->addButton("OK", 1);

	midiWindow->enterModalState(true, ModalCallbackFunction::create(
		[this, midiWindow, inputDevices, outputDevices](int result)
		{
			deviceDialogOpen = false;

			if (result != 1) {
				return;
			}

			// -2 because of the <Select>.
			int deviceFrom = midiWindow->getComboBoxComponent("From")->getSelectedId() - 2;
			int deviceTo = midiWindow->getComboBoxComponent("To")->getSelectedId() - 2;

			if (deviceFrom < 0 || deviceTo < 0) {
				showDeviceError("You must select both input and output");
				return;
			}

			if (pfm2MidiOutput.get() != nullptr) {
				pfm2MidiOutput.reset();
			}
			if (pfm2MidiInput.get() != nullptr) {
				pfm2MidiInput->stop();
				pfm2MidiInput.reset();
			}

			if (deviceFrom < inputDevices.size() && deviceTo < outputDevices.size()) {
				currentMidiInputDevice = inputDevices[deviceFrom].identifier;
				currentMidiOutputDevice = outputDevices[deviceTo].identifier;
			}

			pfm2MidiInput = MidiInput::openDevice(currentMidiInputDevice, this);
			if (pfm2MidiInput.get() == nullptr) {
				showDeviceError("Input cannot be open");
				return;
			}

			pfm2MidiInput->start();

			pfm2MidiOutput = MidiOutput::openDevice(currentMidiOutputDevice);
			if (pfm2MidiOutput.get() == nullptr) {
				resetDevices();
				showDeviceError("Output cannot be open");
				return;
			}

			midiPropertyFile->setValue(MIDI_INPUT, currentMidiInputDevice);
			midiPropertyFile->setValue(MIDI_OUTPUT, currentMidiOutputDevice);
			midiPropertyFile->saveIfNeeded();
		}), true);
}

void Pfm2MidiDevice::showDeviceError(const String& message) {
	AlertWindow::showAsync(MessageBoxOptions()
			.withIconType(AlertWindow::WarningIcon)
			.withTitle("Where is your preenfm ?")
			.withMessage(message)
			.withButton("OK", 1),
		[this](int)
		{
			showErrorMEssage = true;
			choseNewDevices();
		});
}

void Pfm2MidiDevice::addListener(MidiInputCallback *listener) {
	const ScopedLock sl(messageLock);
	listeners.push_back(listener);
}

void Pfm2MidiDevice::removeListener(MidiInputCallback *listener) {
	const ScopedLock sl(messageLock);
	MidiInputCallbackList::iterator iterator = listeners.begin();
	while (iterator != listeners.end() && listeners.size() > 0) {
		if (*iterator == listener) {
			iterator = listeners.erase(iterator);
		}
		else {
			++iterator;
		}
	}
}

void Pfm2MidiDevice::handleIncomingMidiMessage(MidiInput * source, const MidiMessage &midiMessage) {
	MidiInputCallbackList listenersCopy;
	{
		const ScopedLock sl(messageLock);
		listenersCopy = listeners;
	}

	for (MidiInputCallbackList::const_iterator iterator = listenersCopy.begin(); iterator != listenersCopy.end(); ++iterator) {
		(*iterator)->handleIncomingMidiMessage(source, midiMessage);
	}
}

void Pfm2MidiDevice::handlePartialSysexMessage(MidiInput*, const uint8*, int, double) {

}




