/*
 * Copyright 2017 Xavier Hosxe
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef MIDINRPNCONNECTION_H_INCLUDED
#define MIDINRPNCONNECTION_H_INCLUDED

#include "../Device/DeviceConnection.h"
#include "../Pfm2MidiDevice.h"
#include "NrpnCodec.h"

// MIDI/NRPN implementation of the transport-neutral DeviceConnection.
class MidiNrpnConnection : public DeviceConnection, public MidiInputCallback
{
public:
    using IntProvider = std::function<int()>;

    MidiNrpnConnection(IntProvider pfmTypeProvider, IntProvider midiChannelProvider);
    ~MidiNrpnConnection() override;

    void send(const DeviceEvent& event) override;
    void setEventCallback(std::function<void(const DeviceEvent&)> callback) override;

    void open() override;
    void close() override;
    bool isOpen() const override;
    String getDeviceDescription() const override;
    void selectDevice() override;

    void handleIncomingMidiMessage(MidiInput* source, const MidiMessage& message) override;
    void handlePartialSysexMessage(MidiInput* source, const uint8* data, int numBytes, double timestamp) override;

private:
    IntProvider pfmTypeProvider;
    IntProvider midiChannelProvider;
    std::function<void(const DeviceEvent&)> eventCallback;
    SharedResourcePointer<Pfm2MidiDevice> midiDevice;
    NrpnCodec::ParserState parserState;
    CriticalSection sendLock;

    JUCE_DECLARE_WEAK_REFERENCEABLE(MidiNrpnConnection)
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiNrpnConnection)
};

#endif  // MIDINRPNCONNECTION_H_INCLUDED