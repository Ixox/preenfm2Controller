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

#ifndef DEVICEEVENT_H_INCLUDED
#define DEVICEEVENT_H_INCLUDED

#include "../Pfm2ParamIds.h"

// Transport-neutral message exchanged with the device.
struct DeviceEvent
{
    enum class Type
    {
        ParameterValue,
        PresetNameChar,
        Version,
        PushAll,
        PullAll
    };

    Type type = Type::ParameterValue;
    Pfm2ParamId paramId = Pfm2ParamIds::Invalid;
    int rawValue = 0;
};

#endif  // DEVICEEVENT_H_INCLUDED