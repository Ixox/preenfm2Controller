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

#include "MidiNrpnConnection.h"
#include "NrpnParamMap.h"

/**
 * Creates the NRPN/MIDI adapter and registers it on the shared MIDI device.
 * The providers are read for every message so the connection always follows
 * the current editor settings.
 *
 * @param pfmType     returns 1 for preenFM2 or 2 for preenFM3
 * @param midiChannel returns the 1-based MIDI channel
 */
MidiNrpnConnection::MidiNrpnConnection(IntProvider pfmType, IntProvider midiChannel)
    : pfmTypeProvider(std::move(pfmType)),
      midiChannelProvider(std::move(midiChannel))
{
    midiDevice->addListener(this);
}

/**
 * Unregisters the adapter from the shared MIDI device.
 */
MidiNrpnConnection::~MidiNrpnConnection()
{
    midiDevice->removeListener(this);
}

/**
 * Sends one transport-neutral event as an NRPN sequence. Parameters that have
 * no NRPN for the current firmware and invalid channels are dropped.
 * `PushAll` is a no-op because pushing is implemented as a paced parameter
 * dump in the processor. The shared MIDI output is protected by `sendLock`.
 *
 * @param event event to encode and send
 */
void MidiNrpnConnection::send(const DeviceEvent& event)
{
    int nrpn = -1;

    switch (event.type)
    {
    case DeviceEvent::Type::ParameterValue:
    case DeviceEvent::Type::PresetNameChar:
        nrpn = NrpnParamMap::nrpnForParam(event.paramId, pfmTypeProvider());
        break;
    case DeviceEvent::Type::Version:
        nrpn = NrpnParamMap::nrpnForParam(Pfm2ParamIds::VERSION, pfmTypeProvider());
        break;
    case DeviceEvent::Type::PullAll:
        nrpn = NrpnParamMap::nrpnForParam(Pfm2ParamIds::PULL, pfmTypeProvider());
        break;
    case DeviceEvent::Type::PushAll:
        return;
    }

    if (nrpn == -1)
        return;

    const int channel = midiChannelProvider();
    if (channel <= 0)
        return;

    MidiBuffer buffer;
    NrpnCodec::encode(nrpn, event.rawValue, channel, buffer);

    const ScopedLock sl(sendLock);
    midiDevice->sendBlockOfMessagesNow(buffer);
}

/**
 * Stores the callback invoked with incoming events on the message thread.
 *
 * @param callback receiver installed by the processor
 */
void MidiNrpnConnection::setEventCallback(std::function<void(const DeviceEvent&)> callback)
{
    eventCallback = std::move(callback);
}

/**
 * Lifecycle hook. The shared MIDI device is opened by `Pfm2MidiDevice`; this
 * adapter registers itself in the constructor.
 */
void MidiNrpnConnection::open()
{
}

/**
 * Lifecycle hook. Closing is handled by `Pfm2MidiDevice`; this adapter
 * unregisters in the destructor.
 */
void MidiNrpnConnection::close()
{
}

/**
 * Returns true when the shared MIDI device has both an input and an output.
 */
bool MidiNrpnConnection::isOpen() const
{
    return midiDevice->getMidiInput() != nullptr
        && midiDevice->getMidiOutput() != nullptr;
}

/**
 * Returns a short transport name for the UI.
 */
String MidiNrpnConnection::getDeviceDescription() const
{
    return "MIDI";
}

/**
 * Shows the shared MIDI device selection dialog.
 */
void MidiNrpnConnection::selectDevice()
{
    midiDevice->forceChoseNewDevices();
}

/**
 * MIDI-thread callback. Filters by channel, decodes CC 99/98/6/38, maps the
 * wire address to a `Pfm2ParamId`, classifies the event as a parameter,
 * preset-name character or version, and posts it to the message thread through
 * the stored callback. The unused `MidiInput*` source is ignored.
 *
 * @param message incoming MIDI message
 */
void MidiNrpnConnection::handleIncomingMidiMessage(MidiInput*, const MidiMessage& message)
{
    if (!message.isController() || message.getChannel() != midiChannelProvider())
        return;

    const auto value = NrpnCodec::decode(message, parserState);
    if (!value)
        return;

    const Pfm2ParamId paramId = NrpnParamMap::paramIdForNrpn(value->param, pfmTypeProvider());
    if (paramId == Pfm2ParamIds::Invalid)
        return;

    DeviceEvent event;
    event.paramId = paramId;
    event.rawValue = value->value;

    if (paramId >= Pfm2ParamIds::PresetNameChar1 && paramId <= Pfm2ParamIds::PresetNameChar12)
        event.type = DeviceEvent::Type::PresetNameChar;
    else if (paramId == Pfm2ParamIds::VERSION)
        event.type = DeviceEvent::Type::Version;
    else
        event.type = DeviceEvent::Type::ParameterValue;

    WeakReference<MidiNrpnConnection> weakThis(this);
    MessageManager::callAsync([weakThis, event] {
        if (auto* connection = weakThis.get())
            if (connection->eventCallback)
                connection->eventCallback(event);
    });
}

/**
 * Sysex is not used by the NRPN transport; ignored.
 */
void MidiNrpnConnection::handlePartialSysexMessage(MidiInput*, const uint8*, int, double)
{
}