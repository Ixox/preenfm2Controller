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

#ifndef PLUGINPROCESSOR_H_INCLUDED
#define PLUGINPROCESSOR_H_INCLUDED

#include <map>
#include <mutex>
#include <unordered_set>
#include "JuceHeader.h"
#include "Pfm2MidiDevice.h"
#include "Pfm2Parameter.h"
#include "Pfm2ParameterModel.h"
#include "Device/DeviceConnection.h"
#include "Device/DeviceEvent.h"
#include <memory>




class Pfm2AudioProcessorEditor;
//==============================================================================
/**
*/
class Pfm2AudioProcessor : public AudioProcessor
{
public:
	//==============================================================================
	explicit Pfm2AudioProcessor(std::unique_ptr<DeviceConnection> deviceConnection = nullptr);
	~Pfm2AudioProcessor();

	//==============================================================================
	void prepareToPlay(double sampleRate, int samplesPerBlock);
	void releaseResources();

	using AudioProcessor::processBlock;
	void processBlock(AudioBuffer<float>& buffer, MidiBuffer& midiMessages);

	//==============================================================================
	AudioProcessorEditor* createEditor();
	bool hasEditor() const;

	//==============================================================================
	const String getName() const;

	void hostUpdatedParameter(int index);

	bool acceptsMidi() const;
	bool producesMidi() const;
	double getTailLengthSeconds() const;

	//==============================================================================
	int getNumPrograms();
	int getCurrentProgram();
	void setCurrentProgram(int index);
	const String getProgramName(int index);
	void changeProgramName(int index, const String& newName);

	//==============================================================================
	void getStateInformation(MemoryBlock& destData);
	void setStateInformation(const void* data, int sizeInBytes, bool flushNewStateToPreenfm);
	void setStateInformation(const void* data, int sizeInBytes);


	void handleDeviceEvent(const DeviceEvent& event);
	// Parameter observer
	bool isRealtimePriority() const;
	void onParameterUpdated(AudioProcessorParameter *parameter);
	// accessed from editor so must be public
	MidiMessageCollector midiMessageCollector;
	void flushAllParametersToDevice();
	void sendPresetNameToDevice();
	void setPresetName(String newName);
	String getPresetName() { return parameterModel.getPresetName();  }
    void editorClosed();

	void parameterUpdatedForUI(int p);
	void choseNewMidiDevice();

	void setPfmType(int pt);
	void pushAll();
	void pullAll();
	int getPfmType() { return parameterModel.getPfmType();  }

private:
	void applyIncomingParameterValue(int paramIndex, int nrpnValue, int forceIndex);
	int parameterIndex;
	std::unique_ptr<DeviceConnection> connection;
	MidiBuffer newMidiNotes;
	// Shared by all plugin instances
	SharedResourcePointer<Pfm2MidiDevice> pfm2MidiDevice;

	Pfm2ParameterModel parameterModel{false};

	Pfm2AudioProcessorEditor* pfm2Editor;

	//==============================================================================
	JUCE_DECLARE_WEAK_REFERENCEABLE(Pfm2AudioProcessor)
	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Pfm2AudioProcessor)
};


#endif  // PLUGINPROCESSOR_H_INCLUDED
