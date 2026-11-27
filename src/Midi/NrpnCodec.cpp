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

#include "NrpnCodec.h"

/**
 * Encodes one parameter value as the four MIDI CC messages of an NRPN:
 * CC 99/98 carry the 14-bit parameter address and CC 6/38 carry the 14-bit
 * value.
 *
 * @param nrpnParam   14-bit NRPN address
 * @param nrpnValue   14-bit device value
 * @param midiChannel 1-based MIDI channel
 * @param midiBuffer  destination buffer; the four events are appended
 */
void NrpnCodec::encode(int nrpnParam, int nrpnValue, int midiChannel, MidiBuffer& midiBuffer)
{
    const double time = Time::getMillisecondCounterHiRes() * .001;

    MidiMessage byte1 = MidiMessage::controllerEvent(midiChannel, 99, nrpnParam >> 7);
    byte1.setTimeStamp(time);
    midiBuffer.addEvent(byte1, 512);

    MidiMessage byte2 = MidiMessage::controllerEvent(midiChannel, 98, nrpnParam & 0x7f);
    byte2.setTimeStamp(time);
    midiBuffer.addEvent(byte2, 512);

    MidiMessage byte3 = MidiMessage::controllerEvent(midiChannel, 6, nrpnValue >> 7);
    byte3.setTimeStamp(time);
    midiBuffer.addEvent(byte3, 512);

    MidiMessage byte4 = MidiMessage::controllerEvent(midiChannel, 38, nrpnValue & 0x7f);
    byte4.setTimeStamp(time);
    midiBuffer.addEvent(byte4, 512);
}

/**
 * Consumes one incoming controller message and updates the per-connection
 * parser state. CC 99/98 set the parameter bytes and CC 6 sets the value MSB;
 * the sequence is emitted only when CC 38 arrives.
 *
 * @param message controller message to inspect
 * @param state   parser state carried between messages
 * @return        the complete 14-bit address and value on CC 38, otherwise
 *                std::nullopt
 */
std::optional<NrpnCodec::Value> NrpnCodec::decode(const MidiMessage& message, ParserState& state)
{
    if (!message.isController())
        return std::nullopt;

    switch (message.getControllerNumber())
    {
    case 99:
        state.paramMSB = message.getControllerValue();
        break;
    case 98:
        state.paramLSB = message.getControllerValue();
        break;
    case 6:
        state.valueMSB = message.getControllerValue();
        break;
    case 38:
        state.valueLSB = message.getControllerValue();
        return Value{ (state.paramMSB << 7) + state.paramLSB,
                      (state.valueMSB << 7) + state.valueLSB };
    default:
        break;
    }

    return std::nullopt;
}