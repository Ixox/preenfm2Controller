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

#include "JuceHeader.h"
#include "FakeDeviceConnection.h"
#include "PluginProcessor.h"
#include "Pfm2Parameter.h"
#include "Pfm2ParamIds.h"
#include <iostream>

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

Pfm2Parameter* findParameter(Pfm2AudioProcessor& processor, Pfm2ParamId id)
{
    for (auto* parameter : processor.getParameters()) {
        auto* pfmParameter = static_cast<Pfm2Parameter*>(parameter);
        if (pfmParameter->getParamId() == id) {
            return pfmParameter;
        }
    }
    return nullptr;
}
}

int main()
{
    bool ok = true;

    auto fake = std::make_unique<FakeDeviceConnection>();
    FakeDeviceConnection* device = fake.get();
    Pfm2AudioProcessor processor(std::move(fake));

    // Outgoing preset-name characters are dedicated events.
    {
        processor.setPresetName("Hello");
        device->sent_.clear();
        processor.sendPresetNameToDevice();

        ok &= check(device->sent_.size() == 12, "twelve preset-name events");
        if (device->sent_.size() == 12) {
            const DeviceEvent& first = device->sent_[0];
            ok &= check(first.type == DeviceEvent::Type::PresetNameChar, "preset-name event type");
            ok &= check(first.paramId == Pfm2ParamIds::PresetNameChar1, "preset-name char 1 id");
            ok &= check(first.rawValue == 'H', "preset-name char value");
            ok &= check(device->sent_[5].rawValue == 0, "preset-name padding");
        }
    }

    // A UI parameter change sends one parameter event.
    Pfm2Parameter* algo = findParameter(processor, Pfm2ParamIds::ALGO);
    ok &= check(algo != nullptr, "algo parameter exists");
    {
        device->sent_.clear();
        algo->setRealValue(5.0f);

        ok &= check(device->sent_.size() == 1, "ui change emits one event");
        if (device->sent_.size() == 1) {
            const DeviceEvent& event = device->sent_[0];
            ok &= check(event.type == DeviceEvent::Type::ParameterValue, "parameter event type");
            ok &= check(event.paramId == Pfm2ParamIds::ALGO, "parameter event id");
            ok &= check(event.rawValue == 4, "parameter event value");
        }
    }

    // An incoming parameter event updates the value without echoing.
    {
        device->sent_.clear();
        DeviceEvent event;
        event.type = DeviceEvent::Type::ParameterValue;
        event.paramId = Pfm2ParamIds::ALGO;
        event.rawValue = 10;
        device->emit(event);

        ok &= check(juce::approximatelyEqual(algo->getRealValue(), 11.0f), "incoming parameter value");
        ok &= check(device->sent_.empty(), "incoming parameter does not echo");
    }

    // An incoming preset-name character updates the name.
    {
        processor.setPresetName("Hello");
        DeviceEvent event;
        event.type = DeviceEvent::Type::PresetNameChar;
        event.paramId = Pfm2ParamIds::PresetNameChar1;
        event.rawValue = 'J';
        device->emit(event);

        ok &= check(processor.getPresetName() == "Jello", "incoming preset-name char");
    }

    // Version 100 switches pfm2 -> pfm3 and copies Voices to PlayMode.
    {
        ok &= check(processor.getPfmType() == 1, "starts as pfm2");

        Pfm2Parameter* voices = findParameter(processor, Pfm2ParamIds::VOICE);
        Pfm2Parameter* playMode = findParameter(processor, Pfm2ParamIds::PlayModePfm3);
        ok &= check(voices != nullptr, "voices parameter exists");
        ok &= check(playMode != nullptr, "play mode parameter exists");
        voices->setRealValue(8.0f);

        DeviceEvent event;
        event.type = DeviceEvent::Type::Version;
        event.paramId = Pfm2ParamIds::VERSION;
        event.rawValue = 100;
        device->emit(event);

        ok &= check(processor.getPfmType() == 2, "version 100 switches to pfm3");
        ok &= check(juce::approximatelyEqual(playMode->getRealValue(), 2.0f), "voices copied to play mode");
    }

    // Push sends the preset name and all active parameters.
    {
        device->sent_.clear();
        processor.pushAll();

        bool foundAlgo = false;
        bool foundPresetName = false;
        for (const DeviceEvent& event : device->sent_) {
            if (event.paramId == Pfm2ParamIds::ALGO)
                foundAlgo = true;
            if (event.type == DeviceEvent::Type::PresetNameChar)
                foundPresetName = true;
        }
        ok &= check(device->sent_.size() > 12, "push emits parameters and name");
        ok &= check(foundAlgo, "push includes Algo");
        ok &= check(foundPresetName, "push includes the preset name");
    }

    // Pull is a first-class event, and selecting a device is delegated.
    {
        device->sent_.clear();
        processor.pullAll();
        ok &= check(device->sent_.size() == 1, "pull emits one event");
        if (device->sent_.size() == 1) {
            ok &= check(device->sent_[0].type == DeviceEvent::Type::PullAll, "pull event type");
            ok &= check(device->sent_[0].rawValue == 1, "pull event value");
        }

        device->selectCount_ = 0;
        processor.choseNewMidiDevice();
        ok &= check(device->selectCount_ == 1, "device selection is delegated");
    }

    if (ok) {
        std::cout << "All processor tests passed." << std::endl;
    }

    return ok ? 0 : 1;
}