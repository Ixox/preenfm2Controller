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

#ifndef NRNPPARAMMAP_H_INCLUDED
#define NRNPPARAMMAP_H_INCLUDED

#include "../Pfm2ParamIds.h"

// Translation between the transport-neutral Pfm2ParamId values and the
// preenFM2/preenFM3 NRPN wire addresses. This is the only place that knows
// the NRPN numbers.
class NrpnParamMap
{
public:
    static int nrpnForParam(Pfm2ParamId id, int pfmType);
    static Pfm2ParamId paramIdForNrpn(int nrpn, int pfmType);
    static Pfm2ParamId paramIdForPfmType(Pfm2ParamId id, int pfmType);
    static bool isActive(Pfm2ParamId id, int pfmType);
    static int bankIndex(Pfm2ParamId id);
};

#endif  // NRNPPARAMMAP_H_INCLUDED