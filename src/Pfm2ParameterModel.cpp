/*
 * Copyright 2017 Xavier Hosxe
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "Pfm2ParameterModel.h"
#include "Midi/NrpnParamMap.h"


Pfm2ParameterModel::Pfm2ParameterModel(bool owns)
    : ownsParameters(owns)
{
    for (int k = 0; k < Pfm2ParamIds::Max; k++) {
        paramIndexById[k] = -1;
        paramIndexByIdPfm3[k] = -1;
    }
}

Pfm2ParameterModel::~Pfm2ParameterModel()
{
    ownedParameters.clear();
}

void Pfm2ParameterModel::addMidifiedParameter(Pfm2Parameter* param)
{
    parameterList.add(param);
    if (ownsParameters) {
        ownedParameters.add(param);
    }
}

Pfm2Parameter* Pfm2ParameterModel::getParameter(int index) const
{
    if (index < 0 || index >= parameterList.size()) {
        return nullptr;
    }
    return static_cast<Pfm2Parameter*>(parameterList[index]);
}

void Pfm2ParameterModel::buildParameters()
{
    Pfm2Parameter::resetParamIndexCounter();

    Pfm2Parameter* newParam;

    editorWidth = 0;
    editorHeight = 0;

    for (int k = 0; k < Pfm2ParamIds::Max; k++) {
        paramIndexById[k] = -1;
        paramIndexByIdPfm3[k] = -1;
    }

    // Algo
    Pfm2ParamId paramId = Pfm2ParamIds::ALGO;
    newParam = new Pfm2Parameter(String("Algo"), paramId, 1, 1, 28, 1);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    // Velocity
    paramId = Pfm2ParamIds::VELOCITY;
    newParam = new Pfm2Parameter(String("Velocity"), paramId, 1, 0, 16, 1);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    // Voices pfm2 - same NRPN as playMode for pfm3
    paramId = Pfm2ParamIds::VOICE;
    // Save voices Param
    newParam = new Pfm2Parameter(String("Voices"), paramId, 1, 0, 16, 1);
    voicesParam = newParam;
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    // For play mode we use paramIndexByIdPfm3
    paramId = Pfm2ParamIds::PlayModePfm3;
    newParam = new Pfm2Parameter(String("Play Mode pfm3"), paramId, 1, 1, 3, 1);
    playModeParam = newParam;
    addMidifiedParameter(newParam);
    paramIndexByIdPfm3[paramId] = newParam->getParamIndex();

    // Glide
    paramId = Pfm2ParamIds::GLIDE;
    newParam = new Pfm2Parameter(String("Glide"), paramId, 1, 0, 12, 1);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    for (int k = 0; k < 6; k++) {
        paramId = Pfm2ParamIds::MIX1 + k * 2;
        newParam = new Pfm2Parameter(String("Mix " + String(k + 1)), paramId, 100, 0, 1, 1);
        newParam->setOldName(String("Volume " + String(k + 1)));
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();
    }
    for (int k = 0; k < 6; k++) {
        paramId = Pfm2ParamIds::PAN1 + k * 2;
        newParam = new Pfm2Parameter(String("Pan " + String(k + 1)), paramId, 100, -1, 1, 0);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();
    }
    for (int k = 0; k < 6; k++) {
        paramId = Pfm2ParamIds::IM1 + k * 2;
        newParam = new Pfm2Parameter(String("IM " + String(k + 1)), paramId, 100, 0, 16, 1.5);
        addMidifiedParameter(newParam);
        if (k < 5) {
            paramIndexById[paramId] = newParam->getParamIndex();
        }
        else {
            paramIndexByIdPfm3[paramId] = newParam->getParamIndex();
        }
    }
    for (int k = 0; k < 6; k++) {
        paramId = Pfm2ParamIds::IM1_VELOCITY + k * 2;
        newParam = new Pfm2Parameter(String("IM Velocity " + String(k + 1)), paramId, 100, 0, 16, 1);
        addMidifiedParameter(newParam);
        if (k < 5) {
            paramIndexById[paramId] = newParam->getParamIndex();
        }
        else {
            paramIndexByIdPfm3[paramId] = newParam->getParamIndex();
        }
    }
    // OPERATOR
    for (int k = 0; k < 6; k++) {
        //        opShape[k] = new ComboBox("OP"+String(k+1)+" Shape");
        //		0, 7,
        paramId = Pfm2ParamIds::OPERATOR1_SHAPE + k * 4;
        newParam = new Pfm2Parameter(String("Op" + String(k + 1) + " Shape"), paramId, 1, 1, 14, 1);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

    }
    for (int k = 0; k < 6; k++) {
        //        opFrequencyType[k] = new ComboBox("Op"+ String(1) + " Freq Type");
        //        0, 1
        paramId = Pfm2ParamIds::OPERATOR1_FREQUENCY_TYPE + k * 4;
        newParam = new Pfm2Parameter(String("Op" + String(k + 1) + " Freq Type"), paramId, 1, 1, 3, 1);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();
    }
    for (int k = 0; k < 6; k++) {
        //
        //        opFrequency[k] = new Slider("Op" + String(k+1) + " Frequency");
        //        opFrequency[k]->setRange (0, 16, 1.0f / 12.0f);
        paramId = Pfm2ParamIds::OPERATOR1_FREQUENCY + k * 4;
        newParam = new Pfm2Parameter(String("Op" + String(k + 1) + " Frequency"), paramId, 100, 0, 16, 1.0);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();
    }
    for (int k = 0; k < 6; k++) {
        //        opFrequencyFineTune[k] = new Slider("Op"+ String(k+1)+ " Fine Tune");
        //        opFrequencyFineTune[k]->setRange (-1.0f, 1.0f, .01f);
        paramId = Pfm2ParamIds::OPERATOR1_FREQUENCY_FINE_TUNE + k * 4;
        newParam = new Pfm2Parameter(String("Op" + String(k + 1) + " Fine Tune"), paramId, 100, -9, 9, 0);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

    }
    for (int k = 0; k < 6; k++) {
        const char* pointName[] = { " Attk", " Deca", " Sust", " Rele" };
        for (int p = 0; p < 4; p++) {
            paramId = Pfm2ParamIds::ENV1_ATTK + k * 8 + p * 2;
            newParam = new Pfm2Parameter(String("Op" + String(k + 1) + " Env" + pointName[p]), paramId, 100, 0, 16, 1);
            addMidifiedParameter(newParam);
            paramIndexById[paramId] = newParam->getParamIndex();
        }
        const char* pointNameLvl[] = { " Attk lvl", " Deca lvl", " Sust lvl", " Rele lvl" };
        for (int p = 0; p < 4; p++) {
            float level[] = { 1.0, 1.0, 1.0, 0.0 };
            paramId = Pfm2ParamIds::ENV1_ATTK_LEVEL + k * 8 + p * 2;
            newParam = new Pfm2Parameter(String("Op" + String(k + 1) + " Env" + pointNameLvl[p]), paramId, 100, 0, 1, level[p]);
            addMidifiedParameter(newParam);
            paramIndexById[paramId] = newParam->getParamIndex();
        }
        //        enveloppe[k]->setName (TRANS("enveloppe " + String(k+1)));
        //
    }
    for (int k = 0; k < 12; k++) {
        paramId = Pfm2ParamIds::MTX1_SOURCE + k * 4;
        newParam = new Pfm2Parameter(String("Mtx" + String(k + 1) + " Source"), paramId, 1, 1, 100, 1);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

        paramId = Pfm2ParamIds::MTX1_MULTIPLIER + k * 4;
        newParam = new Pfm2Parameter(String("Mtx" + String(k + 1) + " Multiplier"), paramId, 100, -10, 10, 0);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

        paramId = Pfm2ParamIds::MTX1_DESTINATION1 + k * 4;
        newParam = new Pfm2Parameter(String("Mtx" + String(k + 1) + " Destination1"), paramId, 1, 1, 100, 1);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

        paramId = Pfm2ParamIds::MTX1_DESTINATION2 + k * 4;
        newParam = new Pfm2Parameter(String("Mtx" + String(k + 1) + " Destination2"), paramId, 1, 1, 100, 1);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();
    }

    for (int k = 0; k < 3; k++) {
        //        addAndMakeVisible(lfoShape[k] = new ComboBox("LFO"+ String(k+1)+ " Shape"));
        //        lfoShape[k]->addItem("Sin", 1);
        //        lfoShape[k]->addItem("Ramp", 2);
        //        lfoShape[k]->addItem("Saw", 3);
        //        lfoShape[k]->addItem("Square", 4);
        //        lfoShape[k]->addItem("Random", 5);
        paramId = Pfm2ParamIds::LFO1_SHAPE + k * 4;
        newParam = new Pfm2Parameter(String("LFO" + String(k + 1) + " Shape"), paramId, 1, 1, 5, 1);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

        paramId = Pfm2ParamIds::LFO1_FREQUENCY + k * 4;
        newParam = new Pfm2Parameter(String("LFO" + String(k + 1) + " External Sync"), paramId, 1, 9990, 10080, 9990);
        ((Pfm2Parameter*)newParam)->setSendRealValue(true);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

        //        addAndMakeVisible(lfoFrequency[k] = new Slider("LFO"+ String(k+1) + " Frequency"));
        //        lfoFrequency[k]->setRange (0, 24.0f, .01f);
        paramId = Pfm2ParamIds::LFO1_FREQUENCY + k * 4;
        newParam = new Pfm2Parameter(String("LFO" + String(k + 1) + " Frequency"), paramId, 100, 0, 99.9f, 1);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

        //        addAndMakeVisible(lfoBias[k] = new Slider("LFO"+ String(k+1) + " Bias"));
        //        lfoBias[k]->setRange (-1.0f, 1.0f, .01f);
        paramId = Pfm2ParamIds::LFO1_BIAS + k * 4;
        newParam = new Pfm2Parameter(String("LFO" + String(k + 1) + " Bias"), paramId, 100, -1, 1, 0);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

        //        addAndMakeVisible(lfoKsynOnOff[k] = new ComboBox("LFO"+ String(k+1) + " KeySync"));
        //        lfoKsynOnOff[k]->addItem("Off", 1);
        //        lfoKsynOnOff[k]->addItem("On", 2);
        paramId = Pfm2ParamIds::LFO1_KSYN + k * 4;
        newParam = new Pfm2Parameter(String("LFO" + String(k + 1) + " KeySync"), paramId, 1, 1, 2, 1);
        ((Pfm2Parameter*)newParam)->setBias(-1);
        ((Pfm2Parameter*)newParam)->setSendRealValue(true);                                                               
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

        //        addAndMakeVisible(lfoKSync[k] = new Slider("LFO"+ String(k+1) + " KeySync time"));
        //        lfoKSync[k]->setRange (0.0f, 16.0f, .01f);
        paramId = Pfm2ParamIds::LFO1_KSYN + k * 4;
        newParam = new Pfm2Parameter(String("LFO" + String(k + 1) + " KeySync time"), paramId, 100, 0, 16, 0.01f);
        ((Pfm2Parameter*)newParam)->setBias(.01f);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();
    }

    for (int p = 0; p < 4; p++) {
        const char* pointName[] = { " Attk", " Deca", " Sust", " Rele" };
        paramId = Pfm2ParamIds::FREE_ENV1_ATTK + p;
        newParam = new Pfm2Parameter(String(String("Free Env 1") + pointName[p]), paramId, 100, 0, 16, 1);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();
    }

    for (int p = 0; p < 3; p++) {
        const char* pointName[] = { " Sile", " Attk", " Deca" };
        paramId = Pfm2ParamIds::FREE_ENV2_SILENCE + p;
        newParam = new Pfm2Parameter(String(String("Free Env 2") + pointName[p]), paramId, 100, 0, 16, 1);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();
    }

    //"Step Seq " + String(k+1)
    for (int seq = 0; seq < 2; seq++) {
        //        addAndMakeVisible(stepSeqExtMidiSync[k] = new ComboBox("Step Seq " + String(k+1) + " External Sync"));
        //        stepSeqExtMidiSync[k]->setEditableText (false);
        //        stepSeqExtMidiSync[k]->setColour (ComboBox::buttonColourId, Colours::blue);
        //        stepSeqExtMidiSync[k]->setJustificationType (Justification::left);
        //        stepSeqExtMidiSync[k]->addItem("Internal", 1);
        //        stepSeqExtMidiSync[k]->addItem("MC/4", 2);
        //        stepSeqExtMidiSync[k]->addItem("MC/2", 3);
        //        stepSeqExtMidiSync[k]->addItem("MC", 4);
        //        stepSeqExtMidiSync[k]->addItem("MC*2", 5);
        //        stepSeqExtMidiSync[k]->addItem("MC*4", 6);
        //        stepSeqExtMidiSync[k]->setSelectedId(1);
        //        stepSeqExtMidiSync[k]->addListener (this);


        paramId = Pfm2ParamIds::STEPSEQ1_BPM + seq * 4;
        newParam = new Pfm2Parameter(String("Step Seq " + String(seq + 1) + " External Sync"), paramId, 1, 240, 2450, 240);
        ((Pfm2Parameter*)newParam)->setSendRealValue(true);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();


        //        addAndMakeVisible(stepSeqBPM[k] = new Slider("SEQ"+ String(k+1) + " BPM"));
        //        stepSeqBPM[k]->setRange (10, 240.0f, 1.0f);
        //        stepSeqBPM[k]->setSliderStyle (Slider::RotaryVerticalDrag);
        //        stepSeqBPM[k]->setTextBoxStyle (Slider::TextBoxLeft, false, 35, 16);
        //        stepSeqBPM[k]->setDoubleClickReturnValue(true, 3.0f);
        //        stepSeqBPM[k]->setValue(3.0f, dontSendNotification);
        //        stepSeqBPM[k]->addListener (this);

        paramId = Pfm2ParamIds::STEPSEQ1_BPM + seq * 4;
        newParam = new Pfm2Parameter(String("Step Seq " + String(seq + 1) + " BPM"), paramId, 1, 10, 240, 60);
        ((Pfm2Parameter*)newParam)->setBias(10);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();


        //        addAndMakeVisible(stepSeqGate[k] = new Slider("SEQ"+ String(k+1) + " Gate"));
        //        stepSeqGate[k]->setRange (0.0f, 1.0f, 0.01f);
        //        stepSeqGate[k]->setSliderStyle (Slider::LinearHorizontal);
        //        stepSeqGate[k]->setTextBoxStyle (Slider::TextBoxBelow, false, 35, 16);
        //        stepSeqGate[k]->setDoubleClickReturnValue(true, 0.5f);
        //        stepSeqGate[k]->setValue(0.5f, dontSendNotification);
        //        stepSeqGate[k]->addListener (this);

        paramId = Pfm2ParamIds::STEPSEQ1_GATE + seq * 4;
        newParam = new Pfm2Parameter(String("Step Seq " + String(seq + 1) + " Gate"), paramId, 100, 0, 1, .5);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();


        for (int step = 0; step < 16; step++) {
            paramId = Pfm2ParamIds::STEPSEQ1_STEP1 + (seq * 128) + step;
            newParam = new Pfm2Parameter(String(String("Step Seq ") + String(seq + 1) + " Step " + String(step + 1)), paramId, 1, 0, 16, (float)(16 - step));
            addMidifiedParameter(newParam);
            paramIndexById[paramId] = newParam->getParamIndex();
        }
    }

    paramId = Pfm2ParamIds::FREE_ENV2_LOOP;
    newParam = new Pfm2Parameter("Free Env 2 Loop", paramId, 1, 1, 3, 1);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();



    paramId = Pfm2ParamIds::ARP_CLOCK;
    newParam = new Pfm2Parameter(String("Arp clock"), paramId, 1, 1, 3, 1);
    newParam->setOldName("Clock Combo");
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::ARP_BPM;
    newParam = new Pfm2Parameter(String("Arp bpm"), paramId, 1, 10, 240, 60);
    newParam->setOldName("arp bpm slider");
    ((Pfm2Parameter*)newParam)->setBias(10);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::ARP_DIRECTION;
    newParam = new Pfm2Parameter(String("Arp direction"), paramId, 1, 1, 13, 1);
    newParam->setOldName("arp dir combo box");
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::ARP_OCTAVE;
    newParam = new Pfm2Parameter(String("Arp octave"), paramId, 1, 1, 3, 1);
    newParam->setOldName("arp octave slider");
    ((Pfm2Parameter*)newParam)->setBias(1);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::ARP_PATTERN;
    newParam = new Pfm2Parameter(String("Arp pattern"), paramId, 1, 1, 25, 1);
    newParam->setOldName("arp pattern combo box");
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::ARP_DIVISION;
    newParam = new Pfm2Parameter(String("Arp division"), paramId, 1, 1, 17, 1);
    newParam->setOldName("arp division combo box");
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::ARP_DURATION;
    newParam = new Pfm2Parameter(String("Arp duration"), paramId, 1, 1, 17, 1);
    newParam->setOldName("arp duration combo box");
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::ARP_LATCH;
    newParam = new Pfm2Parameter(String("Arp latch"), paramId, 1, 1, 2, 1);
    newParam->setOldName("arp latch combo box");
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::FILTER_TYPE;
    newParam = new Pfm2Parameter(String("Filter type"), paramId, 1, 1, 100, 1);
    newParam->setOldName("Filter Combo");
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::FILTER_PARAM1;
    newParam = new Pfm2Parameter(String("Filter param1"), paramId, 100, 0, 1, .5f);
    newParam->setOldName("filter param1 slider");
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::FILTER_PARAM2;
    newParam = new Pfm2Parameter(String("Filter param2"), paramId, 100, 0, 1, .5f);
    newParam->setOldName("filter param2 slider");
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::FILTER_GAIN;
    newParam = new Pfm2Parameter(String("Filter gain"), paramId, 100, 0, 2, .9f);
    newParam->setOldName("filter gain slider");
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();


    for (int k = 0; k < 3; k++) {
        // addAndMakeVisible(lfoPhase[k] = new SliderPfm2("LFO"+ String(k+1) + " Phase"));
        // lfoPhase[k]->setRange (0, 1.0f, .01f);
        paramId = Pfm2ParamIds::LFO_PHASE1 + k;
        newParam = new Pfm2Parameter(String("LFO" + String(k + 1) + " Phase"), paramId, 100, 0, 1, 0);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();
    }

    for (int n = 0; n < 2; n++) {

        //    addAndMakeVisible(noteBefore[n] = new ComboBox("Note"+ String(n + 1)+" before"));
        //    noteBefore[n]->setEditableText (false);
        //    noteBefore[n]->setJustificationType (Justification::left);
        //    noteBefore[n]->setColour (ComboBox::buttonColourId, Colours::blue);
        //    noteBefore[n]->addItem("Flat", 1);
        //    noteBefore[n]->addItem("+Linear", 2);
        //    noteBefore[n]->addItem("+Linear*8", 3);
        //    noteBefore[n]->addItem("+Exp", 4);
        //    noteBefore[n]->addItem("-Linear", 5);
        //    noteBefore[n]->addItem("-Linear*8", 6);
        //    noteBefore[n]->addItem("-Exp", 7);
        //    noteBefore[n]->setSelectedId(1);
        //    noteBefore[n]->addListener (this);
        paramId = Pfm2ParamIds::NOTE1_BEFORE + n * 4;
        newParam = new Pfm2Parameter(String("Note" + String(n + 1) + " before"), paramId, 1, 1, 7, 5);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();


        //    addAndMakeVisible(noteBreak[n] = new SliderPfm2("Note"+ String(n + 1)+" break"));
        //    noteBreak[n]->setRange (0, 127.0f, 1.0f);
        //    noteBreak[n]->setSliderStyle (Slider::RotaryVerticalDrag);
        //    noteBreak[n]->setTextBoxStyle (Slider::TextBoxBelow, false, 35, 16);
        //    noteBreak[n]->setDoubleClickReturnValue(true, 3.0f);
        //    noteBreak[n]->setValue(3.0f, dontSendNotification);
        //    noteBreak[n]->addListener (this);
        paramId = Pfm2ParamIds::NOTE1_BREAKNOTE + n * 4;
        newParam = new Pfm2Parameter(String("Note" + String(n + 1) + " break"), paramId, 1, 0, 127, 60);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

        //    addAndMakeVisible(noteAfter[n] = new ComboBox("Note"+ String(n + 1)+" after"));
        //    noteAfter[n]->setEditableText (false);
        //    noteAfter[n]->setJustificationType (Justification::left);
        //    noteAfter[n]->setColour (ComboBox::buttonColourId, Colours::blue);
        //    noteAfter[n]->addItem("Flat", 1);
        //    noteAfter[n]->addItem("+Linear", 2);
        //    noteAfter[n]->addItem("+Linear*8", 3);
        //    noteAfter[n]->addItem("+Exp", 4);
        //    noteAfter[n]->addItem("-Linear", 5);
        //    noteAfter[n]->addItem("-Linear*8", 6);
        //    noteAfter[n]->addItem("-Exp", 7);
        //    noteAfter[n]->setSelectedId(1);
        //    noteAfter[n]->addListener (this);
        paramId = Pfm2ParamIds::NOTE1_AFTER + n * 4;
        newParam = new Pfm2Parameter(String("Note" + String(n + 1) + " after"), paramId, 1, 1, 7, 1);
        addMidifiedParameter(newParam);
        paramIndexById[paramId] = newParam->getParamIndex();

    }

    // PFM3
    paramId = Pfm2ParamIds::GlideTypePfm3;
    newParam = new Pfm2Parameter(String("Glide Type"), paramId, 1, 1, 3, 1);
    addMidifiedParameter(newParam);
    paramIndexByIdPfm3[paramId] = newParam->getParamIndex();

    // PFM2 playmode has same NRPN as preenfm3 Glide Type
    paramId = Pfm2ParamIds::PlayModePfm2;
    newParam = new Pfm2Parameter(String("Play Mode pfm2"), paramId, 1, 1, 2, 1);
    newParam->setBias(1);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();
    
    paramId = Pfm2ParamIds::UNISON_SPREAD;
    newParam = new Pfm2Parameter(String("Unison Spread"), paramId, 100, 0, 1, .12f);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    paramId = Pfm2ParamIds::UNISON_DETUNE;
    newParam = new Pfm2Parameter(String("Unison Detune"), paramId, 100, -1, 1, .5f);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    presetName = "New Preset";


    // preenfm2 / 3 selector
    pfmType = 1;
    paramId = Pfm2ParamIds::PfmType;
    newParam = new Pfm2Parameter("pfm Type", paramId, 1, 1, 2, 1);
    newParam->setIsAutomatable(false);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();

    // Midi Channel
    currentMidiChannel = 1;
    paramId = Pfm2ParamIds::MIDI_CHANNEL;
    newParam = new Pfm2Parameter("Midi Channel", paramId, 1, 0, 16, 1);
    newParam->setIsAutomatable(false);
    addMidifiedParameter(newParam);
    paramIndexById[paramId] = newParam->getParamIndex();
}

void Pfm2ParameterModel::setParameterWithPfm2ParamId(Pfm2ParamId param, float pfmValue)
{
    if (param >= Pfm2ParamIds::PresetNameChar1 && param <= Pfm2ParamIds::PresetNameChar12) {
        char newName[13] = "\0\0\0\0\0\0\0\0\0\0\0\0";
        for (int k = 0; k < presetName.length(); k++) {
            newName[k] = presetName[k];
        }
        newName[(int)(param - Pfm2ParamIds::PresetNameChar1)] = (int)pfmValue;
        presetName = String(newName);
    }

    const Pfm2ParamId resolvedId = NrpnParamMap::paramIdForPfmType(param, pfmType);
    int index = paramIndexById[resolvedId];
    if (pfmType == 2 && paramIndexByIdPfm3[resolvedId] != -1) {
        index = paramIndexByIdPfm3[resolvedId];
    }

    if (index == -1) {
        DBG("setParameterWithPfm2ParamId ERROR with param" << param);
        return;
    }

    if (param == Pfm2ParamIds::LFO1_KSYN || param == Pfm2ParamIds::LFO2_KSYN || param == Pfm2ParamIds::LFO3_KSYN) {
        Pfm2Parameter* midifiedComboFP = getParameter(index - 1);
        if (pfmValue > 0.0f) {
            midifiedComboFP->setRealValueNoNotification(2.0f);
        }
        else {
            midifiedComboFP->setRealValueNoNotification(1.0f);
        }
    }

    Pfm2Parameter* midifiedFP = getParameter(index);
    midifiedFP->setPfmBankValue(pfmValue);
}

float Pfm2ParameterModel::getRealValueForPfm2ParamId(Pfm2ParamId param)
{
    if (param >= Pfm2ParamIds::PresetNameChar1 && param <= Pfm2ParamIds::PresetNameChar12) {
        return presetName[(int)(param - Pfm2ParamIds::PresetNameChar1)];
    }

    const Pfm2ParamId resolvedId = NrpnParamMap::paramIdForPfmType(param, pfmType);
    int index = paramIndexById[resolvedId];
    if (pfmType == 2 && paramIndexByIdPfm3[resolvedId] != -1) {
        index = paramIndexByIdPfm3[resolvedId];
    }

    if (index == -1) {
        DBG("getRealValueFromNrpmParam ERROR with param" << param);
        return 0;
    }

    Pfm2Parameter* midifiedFP = getParameter(index);
    return midifiedFP->getPfmBankValue();
}

void Pfm2ParameterModel::getStateInformation(MemoryBlock& destData)
{
    XmlElement xml("PreenFM2AppStatus");

    xml.setAttribute("presetName", presetName.trim());

    for (int p = 0; p < parameterList.size(); p++) {
        Pfm2Parameter* midifiedFP = getParameter(p);

        const Pfm2ParamId id = midifiedFP->getParamId();
        if (!NrpnParamMap::isActive(id, pfmType)) {
            continue;
        }

        float realValue = midifiedFP->getRealValue();
        int iRealValue = realValue * 100.0f + (realValue < 0 ? -.001f : .001f);
        realValue = (float)iRealValue / 100.0f;

        xml.setAttribute(midifiedFP->getNameForXML(), realValue);
    }

    int width = 1000;
    int height = 750;
    if (getEditorSize) {
        getEditorSize(width, height);
    }
    editorWidth = width;
    editorHeight = height;
    xml.setAttribute("EditorWidth", editorWidth);
    xml.setAttribute("EditorHeight", editorHeight);

    AudioProcessor::copyXmlToBinary(xml, destData);
}

void Pfm2ParameterModel::setStateInformation(const void* data, int sizeInBytes, bool flushNewStateToPreenfm)
{
    std::unique_ptr<XmlElement> xmlState(AudioProcessor::getXmlFromBinary(data, sizeInBytes));

    if (xmlState == nullptr) {
        return;
    }

    presetName = xmlState->getStringAttribute("presetName").trim();
    if (onPresetNameChanged) {
        onPresetNameChanged(presetName);
    }

    if (!xmlState->hasTagName("PreenFM2AppStatus")) {
        return;
    }

    for (int p = 0; p < parameterList.size(); p++) {
        Pfm2Parameter* midifiedFP = getParameter(p);
        String nameForXML = midifiedFP->getNameForXML();

        if (!xmlState->hasAttribute(nameForXML)) {
            if (nameForXML.startsWith("Mtx") && nameForXML.endsWith("Destination1")) {
                nameForXML = nameForXML.substring(0, nameForXML.length() - 1);
            }
        }

        if (xmlState->hasAttribute(nameForXML)) {
            float value = (float)xmlState->getDoubleAttribute(nameForXML);
            midifiedFP->setRealValueNoNotification(value);
        }
    }

    if (xmlState->hasAttribute("EditorWidth")) {
        editorWidth = xmlState->getIntAttribute("EditorWidth");
    }
    if (xmlState->hasAttribute("EditorHeight")) {
        editorHeight = xmlState->getIntAttribute("EditorHeight");
    }

    if (xmlState->hasAttribute("pfmType")) {
        Pfm2Parameter* midifiedFP = getParameter(paramIndexById[Pfm2ParamIds::PfmType]);
        pfmType = (int)midifiedFP->getRealValue();
    }

    if ((!xmlState->hasAttribute("pfmType") || pfmType == 1) && !xmlState->hasAttribute("PlayModepfm2")) {
        Pfm2Parameter* midifiedFP = getParameter(paramIndexById[Pfm2ParamIds::PlayModePfm2]);
        midifiedFP->setRealValueNoNotification(1.0f);
    }

    if (onEditorSizeChanged) {
        onEditorSizeChanged(editorWidth, editorHeight);
    }
    if (onPfmTypeChanged) {
        onPfmTypeChanged(pfmType);
    }

    Pfm2Parameter* midifiedFP = getParameter(paramIndexById[Pfm2ParamIds::MIDI_CHANNEL]);
    currentMidiChannel = (int)midifiedFP->getRealValue();

    for (int p = 0; p < parameterList.size(); p++) {
        if (onParameterUpdatedForUI) {
            onParameterUpdatedForUI(p);
        }
    }

    if (flushNewStateToPreenfm) {
        if (onFlushAllParameters) {
            onFlushAllParameters();
        }
    }
}
