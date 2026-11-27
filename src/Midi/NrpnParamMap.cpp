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

#include "NrpnParamMap.h"

namespace
{
constexpr int VoiceNrpn = 2;
constexpr int GlideTypeNrpn = 216;

// The firmware keeps its local settings and commands in the top NRPN bank
// (MSB = 127). They are not normal 0..2047 parameters.
constexpr int PfmTypeNrpn = 127 * 128 + 124;
constexpr int MidiChannelNrpn = 127 * 128 + 125;
constexpr int PushNrpn = 127 * 128 + 126;
constexpr int PullNrpn = 127 * 128 + 127;
}

/**
 * Translates a transport-neutral parameter id into the preenFM NRPN address.
 * The result depends on the firmware because some ids share a wire slot
 * (Voices/PlayMode, Glide Type, IM6) and the local settings/commands live in
 * the top NRPN bank (MSB 127).
 *
 * @param id       parameter id from Pfm2ParamIds
 * @param pfmType  1 = preenFM2, 2 = preenFM3
 * @return         the 14-bit NRPN address, or -1 when the parameter is
 *                 inactive for that firmware
 */
int NrpnParamMap::nrpnForParam(Pfm2ParamId id, int pfmType)
{
    if (id == Pfm2ParamIds::PlayModePfm3)
        return pfmType == 2 ? VoiceNrpn : -1;

    if (id == Pfm2ParamIds::GlideTypePfm3)
        return pfmType == 2 ? GlideTypeNrpn : -1;

    if (id == Pfm2ParamIds::VOICE)
        return pfmType == 1 ? VoiceNrpn : -1;

    if (id == Pfm2ParamIds::PlayModePfm2)
        return pfmType == 1 ? GlideTypeNrpn : -1;

    if (id == Pfm2ParamIds::IM6 || id == Pfm2ParamIds::IM6_VELOCITY)
        return pfmType == 2 ? id - Pfm2ParamIds::IdOffset : -1;

    if (id == Pfm2ParamIds::PfmType)
        return PfmTypeNrpn;
    if (id == Pfm2ParamIds::MIDI_CHANNEL)
        return MidiChannelNrpn;
    if (id == Pfm2ParamIds::PUSH)
        return PushNrpn;
    if (id == Pfm2ParamIds::PULL)
        return PullNrpn;

    const int nrpn = id - Pfm2ParamIds::IdOffset;
    if (nrpn < 0 || nrpn >= 2048)
        return -1;

    return nrpn;
}

/**
 * Reverses the wire mapping: converts a received preenFM NRPN address into a
 * transport-neutral parameter id. Shared slots are resolved for the firmware
 * (NRPN 2 = Voices on pfm2 / Play Mode on pfm3, NRPN 216 = Play Mode on pfm2 /
 * Glide Type on pfm3), and the top-bank commands map to their local ids.
 *
 * @param nrpn     14-bit NRPN address decoded from the MIDI stream
 * @param pfmType  1 = preenFM2, 2 = preenFM3
 * @return         the matching Pfm2ParamId, or Pfm2ParamIds::Invalid when the
 *                 address is outside the supported ranges
 */
Pfm2ParamId NrpnParamMap::paramIdForNrpn(int nrpn, int pfmType)
{
    if (nrpn == PfmTypeNrpn)
        return Pfm2ParamIds::PfmType;
    if (nrpn == MidiChannelNrpn)
        return Pfm2ParamIds::MIDI_CHANNEL;
    if (nrpn == PushNrpn)
        return Pfm2ParamIds::PUSH;
    if (nrpn == PullNrpn)
        return Pfm2ParamIds::PULL;

    if (nrpn < 0 || nrpn >= 2048)
        return Pfm2ParamIds::Invalid;

    if (pfmType == 1)
    {
        if (nrpn == VoiceNrpn)
            return Pfm2ParamIds::VOICE;
        if (nrpn == GlideTypeNrpn)
            return Pfm2ParamIds::PlayModePfm2;
    }
    else
    {
        if (nrpn == VoiceNrpn)
            return Pfm2ParamIds::PlayModePfm3;
        if (nrpn == GlideTypeNrpn)
            return Pfm2ParamIds::GlideTypePfm3;
    }

    return Pfm2ParamIds::IdOffset + nrpn;
}

/**
 * Resolves an id that is shared between firmwares to the id valid for the
 * given firmware: Voices <-> Play Mode pfm3, and pfm2 Play Mode <-> Glide Type
 * pfm3. The model uses this when reading and writing XML state and presets.
 *
 * @param id      logical parameter id
 * @param pfmType 1 = preenFM2, 2 = preenFM3
 * @return        the firmware-specific id, or id unchanged when it is not a
 *                shared slot
 */
Pfm2ParamId NrpnParamMap::paramIdForPfmType(Pfm2ParamId id, int pfmType)
{
    if (pfmType == 2)
    {
        if (id == Pfm2ParamIds::VOICE)
            return Pfm2ParamIds::PlayModePfm3;
        if (id == Pfm2ParamIds::PlayModePfm2)
            return Pfm2ParamIds::GlideTypePfm3;
    }
    else
    {
        if (id == Pfm2ParamIds::PlayModePfm3)
            return Pfm2ParamIds::VOICE;
        if (id == Pfm2ParamIds::GlideTypePfm3)
            return Pfm2ParamIds::PlayModePfm2;
    }

    return id;
}

/**
 * Tells whether a parameter exists on the given firmware. The model uses it to
 * filter XML state and to skip parameters that have no wire address.
 *
 * @param id      logical parameter id
 * @param pfmType 1 = preenFM2, 2 = preenFM3
 * @return        true when the parameter has an NRPN address for that firmware
 */
bool NrpnParamMap::isActive(Pfm2ParamId id, int pfmType)
{
    return nrpnForParam(id, pfmType) != -1;
}

/**
 * Returns the legacy bank field index for a parameter (historically the NRPN
 * number). The packed FlashSynthParams layout is independent of the live
 * transport, so this index is used by the preset/bank tools.
 *
 * @param id parameter id from Pfm2ParamIds
 * @return   the index in the 0..2047 range, or -1 when the id is outside it
 */
int NrpnParamMap::bankIndex(Pfm2ParamId id)
{
    const int nrpn = id - Pfm2ParamIds::IdOffset;
    if (nrpn < 0 || nrpn >= 2048)
        return -1;
    return nrpn;
}