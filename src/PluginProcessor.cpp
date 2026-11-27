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


#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Midi/MidiNrpnConnection.h"
#include <utility>


 //==============================================================================
Pfm2AudioProcessor::Pfm2AudioProcessor(std::unique_ptr<DeviceConnection> deviceConnection)
{
    // Register to midi device after the processor is fully constructed

    pfm2Editor = nullptr;

    parameterModel.getEditorSize = [this](int& width, int& height) {
        if (pfm2Editor != nullptr) {
            width = pfm2Editor->getWidth();
            height = pfm2Editor->getHeight();
        }
    };
    parameterModel.onPresetNameChanged = [this](const String& name) {
        if (pfm2Editor != nullptr) {
            pfm2Editor->setPresetName(name);
        }
    };
    parameterModel.onEditorSizeChanged = [this](int width, int height) {
        if (pfm2Editor != nullptr && width > 0 && height > 0) {
            pfm2Editor->setSize(width, height);
        }
    };
    parameterModel.onPfmTypeChanged = [this](int type) {
        if (pfm2Editor != nullptr) {
            pfm2Editor->setPfmType(type);
        }
    };
    parameterModel.onParameterUpdatedForUI = [this](int p) {
        parameterUpdatedForUI(p);
    };
    parameterModel.onFlushAllParameters = [this] {
        flushAllParametersToDevice();
    };

    parameterModel.buildParameters();
    for (auto* p : parameterModel.getParameters()) {
        auto* midifiedParam = static_cast<Pfm2Parameter*>(p);
        midifiedParam->setProcessor(this);
        addParameter(midifiedParam);
    }

    midiMessageCollector.reset(44100);

    if (deviceConnection != nullptr) {
        connection = std::move(deviceConnection);
    }
    else {
        connection = std::make_unique<MidiNrpnConnection>(
            [this] { return parameterModel.pfmType; },
            [this] { return parameterModel.currentMidiChannel; });
    }
    connection->setEventCallback([this](const DeviceEvent& event) {
        handleDeviceEvent(event);
    });
}

Pfm2AudioProcessor::~Pfm2AudioProcessor()
{
}

//==============================================================================
const String Pfm2AudioProcessor::getName() const
{
    return JucePlugin_Name;
}


bool Pfm2AudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool Pfm2AudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

double Pfm2AudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int Pfm2AudioProcessor::getNumPrograms()
{
    return 1;
}

int Pfm2AudioProcessor::getCurrentProgram()
{
    return 1;
}

void Pfm2AudioProcessor::setCurrentProgram(int)
{
    // Nothing to do;
}

const String Pfm2AudioProcessor::getProgramName(int)
{
    return parameterModel.presetName;
}

void Pfm2AudioProcessor::changeProgramName(int, const String& newName)
{
    setPresetName(newName);
}

//==============================================================================
void Pfm2AudioProcessor::prepareToPlay(double, int)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
}

void Pfm2AudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}


void Pfm2AudioProcessor::processBlock(AudioBuffer<float>& buffer, MidiBuffer& midiMessages)
{

    buffer.clear();

    if (midiMessages.getNumEvents() > 0 && pfm2MidiDevice->getMidiOutput() != nullptr) {
        newMidiNotes.clear();


        int now = (int)Time::getMillisecondCounter();

        for (const auto metadata : midiMessages) {
                MidiMessage message = metadata.getMessage();
                message.setChannel(parameterModel.currentMidiChannel);
                newMidiNotes.addEvent(message, now);
        }
        if (newMidiNotes.getNumEvents() > 0) {
            if (newMidiNotes.getNumEvents() > 1) {
                // DBG("MIDI NOTES : " << newMidiNotes.getNumEvents());
            }
            pfm2MidiDevice->getMidiOutput()->sendBlockOfMessagesNow(newMidiNotes);
        }
    }

    midiMessages.clear();
}

//==============================================================================
bool Pfm2AudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

void Pfm2AudioProcessor::editorClosed() {
    parameterModel.editorWidth = pfm2Editor->getWidth();
    parameterModel.editorHeight = pfm2Editor->getHeight();

    pfm2Editor = nullptr;
}

AudioProcessorEditor* Pfm2AudioProcessor::createEditor()
{

    pfm2Editor = new Pfm2AudioProcessorEditor(this);
    pfm2Editor->setPfmType(parameterModel.pfmType);
    pfm2Editor->setMidiChannel(parameterModel.currentMidiChannel);
    pfm2Editor->setPresetName(parameterModel.presetName);
    if (parameterModel.editorWidth > 0 && parameterModel.editorHeight > 0) {
        pfm2Editor->setSize(parameterModel.editorWidth, parameterModel.editorHeight);
    }

    return pfm2Editor;
}


void Pfm2AudioProcessor::setPfmType(int pt) {
    parameterModel.pfmType = pt; 
    if (pfm2Editor != nullptr) {
        pfm2Editor->setPfmType(parameterModel.pfmType);
    }
}


//==============================================================================
void Pfm2AudioProcessor::getStateInformation(MemoryBlock& destData)
{
    parameterModel.getStateInformation(destData);
}

void Pfm2AudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    parameterModel.setStateInformation(data, sizeInBytes, true);
}

void Pfm2AudioProcessor::setStateInformation(const void* data, int sizeInBytes, bool flushNewStateToPreenfm)
{
    parameterModel.setStateInformation(data, sizeInBytes, flushNewStateToPreenfm);
}

void Pfm2AudioProcessor::parameterUpdatedForUI(int p) {
    if (pfm2Editor) {
        Pfm2Parameter* midifiedFP = (Pfm2Parameter*)getParameters()[p];
        // DBG("TO UI > " << String(p) << " '" << midifiedFP->getNameForXML() << "'  value " << (midifiedFP->getRealValue()) << " param adress : " << (int)midifiedFP);

        pfm2Editor->parametersToUpdate.insert(midifiedFP->getName());
    }
}

void Pfm2AudioProcessor::flushAllParametersToDevice() {
    int sent = 0;
    for (auto* parameter : getParameters()) {
        auto* midifiedFP = static_cast<Pfm2Parameter*>(parameter);
        const Pfm2ParamId id = midifiedFP->getParamId();

        // Local settings are not part of the parameter stream.
        if (id == Pfm2ParamIds::PfmType || id == Pfm2ParamIds::MIDI_CHANNEL
            || id == Pfm2ParamIds::PUSH || id == Pfm2ParamIds::PULL) {
            continue;
        }

        DeviceEvent event;
        event.type = DeviceEvent::Type::ParameterValue;
        event.paramId = id;
        event.rawValue = midifiedFP->getNrpnValue();
        connection->send(event);

        // The preenFM MIDI input ring is only 200 bytes. Feeding a full
        // parameter dump without a pause overflows it and drops messages.
        if (++sent % 8 == 0) {
            juce::Thread::sleep(2);
        }
    }

    // Update the name after the parameters so the display refresh cannot
    // starve the input ring while the dump is being received.
    sendPresetNameToDevice();
}



bool Pfm2AudioProcessor::isRealtimePriority() const {
    return true;
}



/**
 * Values updated by the HOST
 * . Modify value
    . Send NRPN
    . Refresh UI
 */
void Pfm2AudioProcessor::hostUpdatedParameter(int index)
{
    Pfm2Parameter* midifiedFP = (Pfm2Parameter*)getParameters()[index];

    DeviceEvent event;
    event.type = DeviceEvent::Type::ParameterValue;
    event.paramId = midifiedFP->getParamId();
    event.rawValue = midifiedFP->getNrpnValue();
    connection->send(event);

    parameterUpdatedForUI(index);
}


/**
 * Values updated by the PreenFM2 hardware
 * The connection delivers transport-neutral events.
  . Modify Value
  . tell host
  . refresh UI
 */
void Pfm2AudioProcessor::handleDeviceEvent(const DeviceEvent& event) {
    if (event.type == DeviceEvent::Type::PresetNameChar) {
        char newName[13] = "\0\0\0\0\0\0\0\0\0\0\0\0";
        for (int k = 0; k < parameterModel.presetName.length(); k++) {
            newName[k] = parameterModel.presetName[k];
        }
        newName[(int)(event.paramId - Pfm2ParamIds::PresetNameChar1)] = (char)event.rawValue;
        parameterModel.presetName = String(newName);
        if (pfm2Editor) {
            pfm2Editor->setPresetName(parameterModel.presetName);
        }
        return;
    }

    if (event.type == DeviceEvent::Type::Version) {
        if (event.rawValue == 100 && parameterModel.pfmType == 1) {
            parameterModel.pfmType = 2;
            parameterModel.playModeParam->setValue(parameterModel.voicesParam->getValue());
            if (pfm2Editor != nullptr) {
                pfm2Editor->setPfmType(parameterModel.pfmType);
            }
        }
    }

    const Pfm2ParamId id = event.paramId;
    if (id == Pfm2ParamIds::Invalid) {
        return;
    }

    int index = (parameterModel.pfmType == 2)
        ? parameterModel.paramIndexByIdPfm3[id]
        : parameterModel.paramIndexById[id];
    if (index == -1) {
        index = parameterModel.paramIndexById[id];
    }
    if (index == -1) {
        return;
    }
    applyIncomingParameterValue(index, event.rawValue, -1);
}


void Pfm2AudioProcessor::applyIncomingParameterValue(int paramIndex, int nrpnValue, int forceIndex) {
    const Array< AudioProcessorParameter* >parameters = getParameters();
    Pfm2Parameter* midifiedFP = (Pfm2Parameter*)parameters[paramIndex];
    if (midifiedFP != nullptr) {
        float newFloatValue = midifiedFP->getValueFromNrpn(nrpnValue);
        // Redirect to combo ?
        float end = midifiedFP->getMax();
        float start = midifiedFP->getMin();
        if ((newFloatValue > end || newFloatValue < start) && forceIndex == -1) {
            // First remove current Slider value
            if (pfm2Editor) {
                pfm2Editor->removeParamToUpdateUI(midifiedFP->getName());
            }

            // We redirect the value to the previous parameter.
            if (paramIndex > 0) {
                applyIncomingParameterValue(paramIndex - 1, nrpnValue, paramIndex - 1);
            }
            return;
        }
        // Set the value
        // DBG("New Value  '" << nrpnValue);

        midifiedFP->setValueFromNrpn(nrpnValue);
        // Notify host we're not in the message thread so :
        float paramValue = midifiedFP->getValue();
        MessageManager::callAsync(
            [=]() {
            getParameters()[paramIndex]->sendValueChangedMessageToListeners(paramValue);
        }
        );

        parameterUpdatedForUI(paramIndex);
    }
}

void Pfm2AudioProcessor::onParameterUpdated(AudioProcessorParameter *parameter) {
    Pfm2Parameter* midifiedFP = (Pfm2Parameter*)parameter;
    if (midifiedFP != nullptr) {
        int index = midifiedFP->getParamIndex();

        if (index == parameterModel.paramIndexById[Pfm2ParamIds::MIDI_CHANNEL]) {
            parameterModel.currentMidiChannel = (int)midifiedFP->getRealValue();
        }
        else if (index == parameterModel.paramIndexById[Pfm2ParamIds::PfmType]) {
            parameterModel.pfmType = (int)midifiedFP->getRealValue();
        }
        else {
            getParameters()[index]->sendValueChangedMessageToListeners(midifiedFP->getValue());

            DeviceEvent event;
            event.type = DeviceEvent::Type::ParameterValue;
            event.paramId = midifiedFP->getParamId();
            event.rawValue = midifiedFP->getNrpnValue();
            connection->send(event);
        }
    }
}

void Pfm2AudioProcessor::setPresetName(String newName) {
    parameterModel.presetName = newName;
}

void Pfm2AudioProcessor::pushAll() {
    flushAllParametersToDevice();
}

void Pfm2AudioProcessor::pullAll() {
    DeviceEvent event;
    event.type = DeviceEvent::Type::PullAll;
    event.rawValue = 1;
    connection->send(event);
}


void Pfm2AudioProcessor::sendPresetNameToDevice() {
    char nameToSend[13] = "\0\0\0\0\0\0\0\0\0\0\0\0";
    for (int k = 0; k < parameterModel.presetName.length() && k < 12; k++) {
        nameToSend[k] = parameterModel.presetName[k];
    }
    for (int k = 0; k < 12; k++) {
        DeviceEvent event;
        event.type = DeviceEvent::Type::PresetNameChar;
        event.paramId = Pfm2ParamIds::PresetNameChar1 + k;
        event.rawValue = nameToSend[k];
        connection->send(event);
        juce::Thread::sleep(2);
    }
}

void Pfm2AudioProcessor::choseNewMidiDevice() {
    connection->selectDevice();
}

//==============================================================================
// This creates new instances of the plugin..
AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Pfm2AudioProcessor();
}
