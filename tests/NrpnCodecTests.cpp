#include "JuceHeader.h"
#include "Pfm2ParamIds.h"
#include "Midi/NrpnCodec.h"
#include "Midi/NrpnParamMap.h"
#include <iostream>
#include <optional>

namespace
{
bool check(bool condition, const char* message)
{
    if (!condition) {
        std::cerr << "FAIL: " << message << std::endl;
        return false;
    }
    return true;
}
}

int main()
{
    bool ok = true;

    // A complete parameter sequence round-trips.
    {
        MidiBuffer buffer;
        NrpnCodec::encode(0x123, 0x2567, 1, buffer);

        NrpnCodec::ParserState state;
        std::optional<NrpnCodec::Value> decoded;
        for (const auto metadata : buffer) {
            if (auto value = NrpnCodec::decode(metadata.getMessage(), state))
                decoded = value;
        }

        ok &= check(decoded.has_value(), "parameter event was decoded");
        ok &= check(decoded && decoded->param == 0x123, "parameter id matches");
        ok &= check(decoded && decoded->value == 0x2567, "value matches");
    }

    // A partial sequence only produces a value on CC38.
    {
        NrpnCodec::ParserState state;
        ok &= check(!NrpnCodec::decode(MidiMessage::controllerEvent(1, 99, 0x02), state).has_value(),
                    "no value after param MSB");
        ok &= check(!NrpnCodec::decode(MidiMessage::controllerEvent(1, 98, 0x23), state).has_value(),
                    "no value after param LSB");
        ok &= check(!NrpnCodec::decode(MidiMessage::controllerEvent(1, 6, 0x4A), state).has_value(),
                    "no value after value MSB");

        const auto value = NrpnCodec::decode(MidiMessage::controllerEvent(1, 38, 0x67), state);
        ok &= check(value.has_value(), "value after CC38");
        ok &= check(value && value->param == 0x123, "partial param id matches");
        ok &= check(value && value->value == 0x2567, "partial value matches");
    }

    // Non-controller messages are ignored.
    {
        NrpnCodec::ParserState state;
        const auto message = MidiMessage::noteOn(1, 60, 1.0f);
        ok &= check(!NrpnCodec::decode(message, state).has_value(), "note ignored");
    }

    // Preset-name characters use the same encoding.
    {
        MidiBuffer buffer;
        NrpnCodec::encode(Pfm2ParamIds::PresetNameChar1 + 3, 'A', 1, buffer);

        NrpnCodec::ParserState state;
        std::optional<NrpnCodec::Value> decoded;
        for (const auto metadata : buffer) {
            if (auto value = NrpnCodec::decode(metadata.getMessage(), state))
                decoded = value;
        }

        ok &= check(decoded && decoded->param == Pfm2ParamIds::PresetNameChar1 + 3,
                    "letter parameter id matches");
        ok &= check(decoded && decoded->value == 'A', "letter value matches");
    }

    // The NRPN map keeps the pfm2/pfm3 special cases apart.
    {
        using namespace Pfm2ParamIds;
        ok &= check(NrpnParamMap::paramIdForNrpn(2, 1) == VOICE,
                    "pfm2 NRPN 2 is Voices");
        ok &= check(NrpnParamMap::paramIdForNrpn(2, 2) == PlayModePfm3,
                    "pfm3 NRPN 2 is Play Mode");
        ok &= check(NrpnParamMap::paramIdForNrpn(216, 1) == PlayModePfm2,
                    "pfm2 NRPN 216 is Play Mode");
        ok &= check(NrpnParamMap::paramIdForNrpn(216, 2) == GlideTypePfm3,
                    "pfm3 NRPN 216 is Glide Type");
        ok &= check(NrpnParamMap::paramIdForNrpn(16380, 1) == PfmType,
                    "NRPN 16380 is pfm type");
        ok &= check(NrpnParamMap::paramIdForNrpn(16381, 1) == MIDI_CHANNEL,
                    "NRPN 16381 is MIDI channel");
        ok &= check(NrpnParamMap::paramIdForNrpn(16382, 1) == PUSH,
                    "NRPN 16382 is push");
        ok &= check(NrpnParamMap::paramIdForNrpn(16383, 1) == PULL,
                    "NRPN 16383 is pull");
        ok &= check(NrpnParamMap::nrpnForParam(PfmType, 1) == 16380,
                    "pfm type maps to the top NRPN bank");
        ok &= check(NrpnParamMap::nrpnForParam(MIDI_CHANNEL, 1) == 16381,
                    "MIDI channel maps to the top NRPN bank");
        ok &= check(NrpnParamMap::nrpnForParam(PUSH, 1) == 16382,
                    "push maps to the top NRPN bank");
        ok &= check(NrpnParamMap::nrpnForParam(PULL, 1) == 16383,
                    "pull maps to the top NRPN bank");
        ok &= check(NrpnParamMap::nrpnForParam(PresetNameChar1, 1) == 228,
                    "preset name char 1 maps to NRPN 228");
        ok &= check(NrpnParamMap::nrpnForParam(PresetNameChar12, 1) == 239,
                    "preset name char 12 maps to NRPN 239");
        ok &= check(NrpnParamMap::nrpnForParam(VOICE, 1) == 2,
                    "Voices maps to NRPN 2 on pfm2");
        ok &= check(NrpnParamMap::nrpnForParam(VOICE, 2) == -1,
                    "Voices is inactive on pfm3");
        ok &= check(NrpnParamMap::nrpnForParam(PlayModePfm3, 2) == 2,
                    "Play Mode maps to NRPN 2 on pfm3");
        ok &= check(NrpnParamMap::nrpnForParam(PlayModePfm2, 2) == -1,
                    "pfm2 Play Mode is inactive on pfm3");
        ok &= check(NrpnParamMap::nrpnForParam(GLIDE_TYPE, 1) == 216,
                    "Glide Type maps to NRPN 216 on pfm2");
        ok &= check(NrpnParamMap::nrpnForParam(GlideTypePfm3, 2) == 216,
                    "Glide Type maps to NRPN 216 on pfm3");
        ok &= check(NrpnParamMap::paramIdForPfmType(VOICE, 2) == PlayModePfm3,
                    "Voices resolves to Play Mode on pfm3");
        ok &= check(NrpnParamMap::paramIdForPfmType(PlayModePfm2, 2) == GlideTypePfm3,
                    "pfm2 Play Mode resolves to Glide Type on pfm3");
        ok &= check(NrpnParamMap::isActive(IM6, 1) == false,
                    "IM6 is inactive on pfm2");
        ok &= check(NrpnParamMap::isActive(IM6, 2) == true,
                    "IM6 is active on pfm3");
    }

    if (!ok)
        return 1;

    std::cout << "NrpnCodec tests passed" << std::endl;
    return 0;
}