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

#ifndef NRPNCODEC_H_INCLUDED
#define NRPNCODEC_H_INCLUDED

#include "JuceHeader.h"
#include <optional>

// NRPN framing for the preenFM parameter protocol.
// This is the only place that knows about CC 99/98/6/38.
class NrpnCodec
{
public:
    struct Value
    {
        int param = 0;
        int value = 0;
    };

    struct ParserState
    {
        int paramMSB = 0;
        int paramLSB = 0;
        int valueMSB = 0;
        int valueLSB = 0;
    };

    static void encode(int nrpnParam, int nrpnValue, int midiChannel, MidiBuffer& midiBuffer);
    static std::optional<Value> decode(const MidiMessage& message, ParserState& state);

private:
    NrpnCodec() = delete;
};

#endif  // NRPNCODEC_H_INCLUDED