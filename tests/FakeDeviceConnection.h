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

#ifndef FAKEDEVICECONNECTION_H_INCLUDED
#define FAKEDEVICECONNECTION_H_INCLUDED

#include "Device/DeviceConnection.h"
#include <functional>
#include <utility>
#include <vector>

// Test double: records outgoing events and lets tests inject incoming ones.
class FakeDeviceConnection : public DeviceConnection
{
public:
    void send(const DeviceEvent& event) override
    {
        sent_.push_back(event);
    }

    void setEventCallback(std::function<void(const DeviceEvent&)> callback) override
    {
        eventCallback_ = std::move(callback);
    }

    void open() override { open_ = true; }
    void close() override { open_ = false; }
    bool isOpen() const override { return open_; }
    String getDeviceDescription() const override { return "fake"; }
    void selectDevice() override { ++selectCount_; }

    void emit(const DeviceEvent& event)
    {
        if (eventCallback_) {
            eventCallback_(event);
        }
    }

    std::vector<DeviceEvent> sent_;
    int selectCount_ = 0;

private:
    std::function<void(const DeviceEvent&)> eventCallback_;
    bool open_ = false;
};

#endif  // FAKEDEVICECONNECTION_H_INCLUDED