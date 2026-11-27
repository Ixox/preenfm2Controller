/*
 * Copyright 2017 Xavier Hosxe
 *
 * Author: Xavier Hosxe (xavier <dot> hosxe
 *                      (at) g m a i l <dot> com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef PFM2PARAMETERMODEL_H_INCLUDED
#define PFM2PARAMETERMODEL_H_INCLUDED

#include "JuceHeader.h"
#include "Pfm2Parameter.h"
#include "Pfm2ParamIds.h"


// Parameter set, device-ID maps and preset XML conversion shared by the live
// processor and the offline bank/preset converter (PfmPreset).
class Pfm2ParameterModel
{
public:
    // ownsParameters: true when this model is used stand-alone (PfmPreset);
    // false when the parameters are handed to an AudioProcessor via addParameter.
    explicit Pfm2ParameterModel(bool ownsParameters = true);
    ~Pfm2ParameterModel();

    void buildParameters();
    void addMidifiedParameter(Pfm2Parameter* param);

    const Array<AudioProcessorParameter*>& getParameters() const { return parameterList; }
    int getNumParameters() const { return parameterList.size(); }
    Pfm2Parameter* getParameter(int index) const;

    void setPresetName(String newName) { presetName = newName; }
    String getPresetName() const { return presetName; }
    void setPfmType(int pt) { pfmType = pt; }
    int getPfmType() const { return pfmType; }
    int getMidiChannel() const { return currentMidiChannel; }
    void setMidiChannel(int c) { currentMidiChannel = c; }

    void setParameterWithPfm2ParamId(Pfm2ParamId param, float pfmValue);
    float getRealValueForPfm2ParamId(Pfm2ParamId param);

    void getStateInformation(MemoryBlock& destData);
    void setStateInformation(const void* data, int sizeInBytes, bool flushNewStateToPreenfm);

    // Hooks used by the live processor. The offline model leaves them empty.
    std::function<void(const String&)> onPresetNameChanged;
    std::function<void(int, int)> onEditorSizeChanged;
    std::function<void(int)> onPfmTypeChanged;
    std::function<void(int)> onParameterUpdatedForUI;
    std::function<void()> onFlushAllParameters;
    std::function<void(int&, int&)> getEditorSize;

    int paramIndexById[Pfm2ParamIds::Max];
    int paramIndexByIdPfm3[Pfm2ParamIds::Max];
    int editorWidth = 0;
    int editorHeight = 0;
    String presetName;
    int pfmType = 1;
    int currentMidiChannel = 1;
    Pfm2Parameter* playModeParam = nullptr;
    Pfm2Parameter* voicesParam = nullptr;

private:
    bool ownsParameters;
    OwnedArray<Pfm2Parameter> ownedParameters;
    Array<AudioProcessorParameter*> parameterList;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Pfm2ParameterModel)
};

#endif  // PFM2PARAMETERMODEL_H_INCLUDED
