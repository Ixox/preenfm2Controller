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

#ifndef DEVICECONNECTION_H_INCLUDED
#define DEVICECONNECTION_H_INCLUDED

#include "JuceHeader.h"
#include "DeviceEvent.h"
#include <functional>

// Transport-neutral two-way connection to the device.
class DeviceConnection
{
public:
    virtual ~DeviceConnection() = default;

    virtual void send(const DeviceEvent& event) = 0;
    virtual void setEventCallback(std::function<void(const DeviceEvent&)> callback) = 0;

    virtual void open() = 0;
    virtual void close() = 0;
    virtual bool isOpen() const = 0;
    virtual String getDeviceDescription() const = 0;
    virtual void selectDevice() = 0;
};

#endif  // DEVICECONNECTION_H_INCLUDED