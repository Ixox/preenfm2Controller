# NRPN isolation and transport-neutral connection

Status: Phases 1-4 implemented; codec and processor tests exist, no UI tests.
Hardware round-trip verified in both directions.

## Progress

- Phase 1 is implemented: [NrpnCodec.h](../src/Midi/NrpnCodec.h) and
  [NrpnCodec.cpp](../src/Midi/NrpnCodec.cpp) own the CC 99/98/6/38 framing.
  [MidifiedFloatParameter.cpp](../src/Pfm2Parameter.cpp) and
  [PluginProcessor.cpp](../src/PluginProcessor.cpp) delegate to it.
- Phase 2 is implemented: `Pfm2ParamIds`/`NrpnParamMap` replace the raw NRPN
  IDs in the model, parameters and preset tools; `Pfm2Parameter` replaces
  `MidifiedFloatParameter`; push/pull are processor methods.
- Phase 3 is implemented: `Pfm2AudioProcessor` owns a
  [DeviceConnection](../src/Device/DeviceConnection.h); the
  [MidiNrpnConnection](../src/Midi/MidiNrpnConnection.cpp) adapter turns
  `DeviceEvent`s into NRPN and marshals incoming messages to
  [handleDeviceEvent()](../src/PluginProcessor.cpp#L300). The old
  `midiOutBuffer`/`flushMidiOut()` path and the dead
  `MainTabs::setMidiOutBuffer()` hand-off are gone. Host note forwarding in
  `processBlock()` still uses the shared `Pfm2MidiDevice`.
- Phase 4 is implemented for the processor: its constructor accepts an
  optional `std::unique_ptr<DeviceConnection>`, and
  [FakeDeviceConnection.h](../tests/FakeDeviceConnection.h) records outgoing
  events and injects incoming ones. [ProcessorTests.cpp](../tests/ProcessorTests.cpp)
  covers preset-name, parameter, version and pull/push event flow.
- Optional headless tests live in [NrpnCodecTests.cpp](../tests/NrpnCodecTests.cpp)
  and [ProcessorTests.cpp](../tests/ProcessorTests.cpp); configure with
  `-DPFM_BUILD_TESTS=ON`, then run `ctest --test-dir build`.

## Decisions already taken

- The connection API is **event-based**: one `DeviceEvent` type and one
  `send()` path.
- The editor **keeps its current "Midi" button/dialog**. Only the
  implementation behind the processor changes.
- The **processor owns the connection**. The editor continues to talk to
  high-level `Pfm2AudioProcessor` methods.
- Preset name, version, push and pull are **first-class events**, not special
  parameter IDs.
- Device parameter IDs are **new and transport-neutral**. NRPN numbers live
  only in the NRPN adapter's mapping table.
- NRPN-specific names are **renamed in this refactor**
  (`MidifiedFloatParameter`, `nrpnIndex`, `PreenNrpn.h`, etc.).
- Host MIDI notes keep a **separate path**: `processBlock()` continues to
  forward notes to MIDI; the connection covers parameters only.
- Incoming connection events are delivered on the **message thread**.
- Add a **fake connection and headless NRPN codec tests**.
- `Pfm2ParamId` is an **integer type with named constants**; the IDs are
  independent of the NRPN numbers.
- Preset/bank conversion keeps the packed `FlashSynthParams` layout and maps
  `Pfm2ParamId` through the NRPN/bank table.
- Multiple instances: each processor owns its own `MidiNrpnConnection`, backed
  by the shared `Pfm2MidiDevice` (one MIDI port for the process).
- Push/Pull become processor methods (`pushAll()`/`pullAll()`); the dummy
  push/pull parameters are removed.
- MIDI channel and pfm type remain normal parameters with `Pfm2ParamId`.
- The refactor covers both the standalone app and the plugin.

## Goal

Make the editor, processor and parameter model independent of **NRPN/MIDI** by
moving every NRPN wire detail behind a narrow connection interface. NRPN stays
the only implementation for now, but it becomes a replaceable adapter: another
link can be added later without changing the editor, the model or the
preset/bank tools.

## Non-goals

- No second connection implementation in this refactor.
- No transport-selection UI.
- No change to the preset/bank file layout.
- No change to how host MIDI notes are forwarded in `processBlock()`.

## Current flow

> Historical note: this section describes the pre-migration flow. The class is
> now `Pfm2Parameter`, NRPN framing is in `NrpnCodec`, and NRPN addressing is
> in `NrpnParamMap`.

### Editor or host to device (outgoing)

1. A UI panel maps a control to a `MidifiedFloatParameter` and calls
   `setRealValue()` in
   [PanelOfComponents.h:140-190](../src/UI/PanelOfComponents.h#L140-L190).
2. `MidifiedFloatParameter::setRealValue()` calls
   `Pfm2AudioProcessor::onParameterUpdated()` in
   [MidifiedFloatParameter.cpp:40-45](../src/Pfm2Parameter.cpp#L40-L45).
3. `onParameterUpdated()` handles push/pull/channel/type specially; otherwise
   it calls `MidifiedFloatParameter::addNrpn()` and `flushMidiOut()` in
   [PluginProcessor.cpp:390-431](../src/PluginProcessor.cpp#L390-L431).
4. `MidifiedFloatParameter::addNrpn()` builds four CC messages into a
   `MidiBuffer` in
   [MidifiedFloatParameter.cpp:72-89](../src/Pfm2Parameter.cpp#L72-L89).
5. `Pfm2AudioProcessor::flushMidiOut()` sends that buffer through
   `Pfm2MidiDevice` in
   [PluginProcessor.cpp:428-431](../src/PluginProcessor.cpp#L428-L431) and
   [Pfm2MidiDevice.cpp:107-114](../src/Pfm2MidiDevice.cpp#L107-L114).
6. Host automation enters through `MidifiedFloatParameter::setValue()`, which
   calls `Pfm2AudioProcessor::hostUpdatedParameter()` and also ends in
   `addNrpn()` + `flushMidiOut()`:
   [MidifiedFloatParameter.cpp:27-33](../src/Pfm2Parameter.cpp#L27-L33)
   and [PluginProcessor.cpp:292-301](../src/PluginProcessor.cpp#L292-L301).
7. Push-all is `Pfm2AudioProcessor::flushAllParametrsToNrpn()`, which walks
   every parameter, applies the pfm2/pfm3 filters, and calls `addNrpn()` in
   [PluginProcessor.cpp:235-276](../src/PluginProcessor.cpp#L235-L276).
8. The preset name is sent as twelve NRPN letter messages by
   `Pfm2AudioProcessor::sendNrpnPresetName()` in
   [PluginProcessor.cpp:438-465](../src/PluginProcessor.cpp#L438-L465).
9. Separately, `Pfm2AudioProcessor::processBlock()` forwards host MIDI notes
   directly to the MIDI output in
   [PluginProcessor.cpp:146-171](../src/PluginProcessor.cpp#L146-L171).

### Device to editor (incoming)

1. `Pfm2MidiDevice::handleIncomingMidiMessage()` fans the message out to its
   listeners in
   [Pfm2MidiDevice.cpp:253-263](../src/Pfm2MidiDevice.cpp#L253-L263).
2. `Pfm2AudioProcessor::handleIncomingMidiMessage()` accumulates CC 99/98/6/38
   and, on CC 38, calls `handleIncomingNrpn()` through
   `MessageManager::callAsync` in
   [PluginProcessor.cpp:467-496](../src/PluginProcessor.cpp#L467-L496).
3. `Pfm2AudioProcessor::handleIncomingNrpn()` handles preset-name letters and
   pfm3 detection, maps the NRPN param through `nrpnIndex`/`nrpnIndexPfm3`, and
   calls `sendMidiForParameter()` in
   [PluginProcessor.cpp:311-353](../src/PluginProcessor.cpp#L311-L353).
4. `sendMidiForParameter()` converts the raw NRPN value to a real value,
   handles out-of-range/combo redirection, updates the parameter, notifies the
   host asynchronously, and marks the parameter for a UI refresh in
   [PluginProcessor.cpp:356-388](../src/PluginProcessor.cpp#L356-L388).
5. The editor timer drains `parametersToUpdate` and updates the panels in
   [PluginEditor.cpp:78-87](../src/PluginEditor.cpp#L78-L87).
6. Push/pull, MIDI channel, and pfm type are special-cased in
   `Pfm2AudioProcessor::onParameterUpdated()` in
   [PluginProcessor.cpp:390-426](../src/PluginProcessor.cpp#L390-L426).

## Coupling inventory

- [MidifiedFloatParameter.h:59-112](../src/Pfm2Parameter.h#L59-L112)
  and [MidifiedFloatParameter.cpp:72-89](../src/Pfm2Parameter.cpp#L72-L89):
  NRPN ID, MSB/LSB split, raw value encoding, `MidiBuffer`, and a
  `Pfm2AudioProcessor*` back-pointer.
- [PluginProcessor.h:86-116](../src/PluginProcessor.h#L86-L116) and
  [PluginProcessor.cpp:311-496](../src/PluginProcessor.cpp#L311-L496):
  NRPN parser state, outgoing `MidiBuffer`, special NRPN 2044-2047, preset-name
  letter messages, `Pfm2MidiDevice` ownership.
- [Pfm2ParameterModel.h:64-65](../src/Pfm2ParameterModel.h#L64-L65):
  `nrpnIndex`/`nrpnIndexPfm3` are NRPN-named maps. Their special slots 2044-2047
  are created in
  [Pfm2ParameterModel.cpp:496-530](../src/Pfm2ParameterModel.cpp#L496-L530).
- [Pfm2ParameterModel.cpp:530-583](../src/Pfm2ParameterModel.cpp#L530-L583):
  `setParameterWithNrpmParamAndRealValue()` and `getRealValueForPfmBank()` use
  NRPN IDs as parameter IDs for preset/bank conversion.
- [PfmPreset.cpp:102-113](../src/Standalone/pfmPreset.cpp#L102-L113) and
  [PfmPreset.cpp:223-296](../src/Standalone/pfmPreset.cpp#L223-L296):
  `.pfm`/bank conversion uses NRPN constants as field indices.
- [MainTabs.cpp:178-250](../src/UI/MainTabs.cpp#L178-L250):
  the UI calls `Pfm2AudioProcessor::setPresetName()`,
  `Pfm2AudioProcessor::sendNrpnPresetName()`, and
  `Pfm2AudioProcessor::choseNewMidiDevice()`.
- [MainTabs.cpp:314-316](../src/UI/MainTabs.cpp#L314-L316):
  `setMidiOutBuffer()` stores a `MidiBuffer*` that is never used again.
- [Pfm2MidiDevice.cpp:44-88](../src/Pfm2MidiDevice.cpp#L44-L88) and
  [Pfm2MidiDevice.cpp:136-220](../src/Pfm2MidiDevice.cpp#L136-L220):
  MIDI-specific device discovery, dialog, persistence, and shared ownership.
- [PluginProcessor.cpp:146-171](../src/PluginProcessor.cpp#L146-L171):
  a second, unrelated MIDI path (host notes to device).

## Target architecture

### 1. Device parameter model

The model uses new transport-neutral IDs and no MIDI types:

- Add `Pfm2ParamId` in `src/Pfm2ParamId.h` as an integer type with named
  constants (`using Pfm2ParamId = int;` plus `constexpr Pfm2ParamId` values).
  The values are independent of the NRPN numbers.
- `MidifiedFloatParameter` is renamed (for example `Pfm2Parameter`) and stores
  a `Pfm2ParamId`, not `nrpnParam`.
- `Pfm2ParameterModel` uses `paramIndexById` / `paramIndexByIdPfm3` to map
  `Pfm2ParamId` to the parameter list index.
- Raw value conversion (`valueMultiplier`, `min`, `bias`, `sendRealValue`) is
  expressed as `getRawValue()` / `setRawValue(int)`. This is device value
  encoding, not wire framing.
- The parameter no longer calls `Pfm2AudioProcessor` directly. It exposes a
  small callback/listener, e.g. `std::function<void(Pfm2Parameter&)> onChange`.
- `Pfm2ParamId` is also the key used by the XML state and by `PfmPreset`.
  The existing XML names can stay; the bank format keeps its packed layout and
  is mapped through the same ID table (see open questions).

### 2. NRPN parameter map

- Add `NrpnParamMap` (or `NrpnParamIds`) mapping each `Pfm2ParamId` to:
  - the preenFM2 NRPN number;
  - the preenFM3 NRPN number when it differs;
  - the bank field index used by `PfmPreset` (currently the NRPN number).
- This map is the only place where the old NRPN numbers live.
- Outgoing: the adapter turns `DeviceEvent{paramId, rawValue}` into NRPN
  messages through this map.
- Incoming: the adapter turns NRPN messages into
  `DeviceEvent{paramId, rawValue}` through the reverse lookup.
- `PfmPreset` can use the same map to find the bank field order, without
  depending on MIDI.

### 3. Connection abstraction

- `DeviceEvent`: parameter value, preset name chunk, version/pfm type,
  push-all, pull-all, plus optional connection status.
- `DeviceConnection`: `send(DeviceEvent)`, `setEventCallback()`, `open()`,
  `close()`, `isOpen()`, `getDeviceDescription()`.
- `Pfm2AudioProcessor` owns a `std::unique_ptr<DeviceConnection>` (one
  `MidiNrpnConnection` per processor, using the shared `Pfm2MidiDevice`) and
  never builds or parses wire messages.
- The editor keeps calling high-level processor methods; it does not see the
  connection.
- Incoming events are marshalled to the message thread.

### 4. NRPN adapter (the only implementation for now)

- `NrpnCodec`: stateless encode/decode between `DeviceEvent` and MIDI. It owns
  CC 99/98/6/38 framing, the MSB/LSB parser state, and the twelve preset-name
  letter messages.
- `MidiNrpnConnection`: implements `DeviceConnection` by composing
  `Pfm2MidiDevice`, `NrpnParamMap` and `NrpnCodec`. It owns batching/flush,
  the device dialog, and the incoming-message hand-off.
- Replacing NRPN later means replacing this adapter, not touching the editor,
  the model, or the parameter class.

### Proposed file layout

```text
src/Pfm2ParamIds.h
src/Pfm2Parameter.h/.cpp          (renamed MidifiedFloatParameter)
src/Device/
    DeviceEvent.h
    DeviceConnection.h
src/Midi/
    NrpnParamMap.h/.cpp
    NrpnCodec.h/.cpp
    MidiNrpnConnection.h/.cpp
tests/
    FakeDeviceConnection.h
    ProcessorTests.cpp
```

### Draft event contract

```cpp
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
    Pfm2ParamId paramId;      // transport-neutral
    int rawValue = 0;         // device value, same scale as firmware
    String text;              // preset name chunks if needed
};

class DeviceConnection
{
public:
    virtual ~DeviceConnection() = default;

    virtual void send (const DeviceEvent&) = 0;
    virtual void setEventCallback (std::function<void (const DeviceEvent&)>) = 0;

    virtual void open() = 0;
    virtual void close() = 0;
    virtual bool isOpen() const = 0;
    virtual String getDeviceDescription() const = 0;
};
```

## Migration phases

### Phase 1 - Extract the NRPN codec

- Add `NrpnCodec` with:
  - `encode(DeviceEvent, midiChannel, MidiBuffer&)`
  - `decode(MidiMessage, NrpnParserState&) -> optional<DeviceEvent>`
- Move the CC framing from `MidifiedFloatParameter::addNrpn()`,
  `sendNrpnPresetName()`, and `handleIncomingMidiMessage()` into the codec.
- Keep value conversion in the parameter/model.
- No behaviour change; add codec unit tests.

### Phase 2 - Introduce transport-neutral IDs

- Add `Pfm2ParamId` and `NrpnParamMap`.
- Rename `MidifiedFloatParameter` to `Pfm2Parameter`, `nrpnParam` to
  `Pfm2ParamId`, `nrpnIndex` to `paramIndexById`, `nrpnIndexPfm3` to
  `paramIndexByIdPfm3`.
- Update `Pfm2ParameterModel`, `PfmPreset` and the XML state handling.
- Replace the push/pull parameters with `pushAll()`/`pullAll()` and update
  `setStateInformation()`.
- Remove NRPN numbers from the model; only `NrpnParamMap`/`NrpnCodec` know
  them.

### Phase 3 - Introduce the connection

- Add `DeviceEvent` and `DeviceConnection`.
- Implement `MidiNrpnConnection` around `Pfm2MidiDevice`, `NrpnParamMap` and
  `NrpnCodec`.
- Replace `midiOutBuffer`/`flushMidiOut()` with `connection->send(...)`.
- Replace the parser in `handleIncomingMidiMessage()` with the connection
  callback and a new `handleDeviceEvent()`.
- Move `choseNewMidiDevice()` behind the connection.
- Remove the dead `MainTabs::midiOutBuffer_`/`setMidiOutBuffer()` hand-off.

### Phase 4 - Tests and cleanup

- Headless codec tests: encode/decode round-trip, parameter/preset-name/version,
  malformed CC sequences.
- `FakeDeviceConnection` for processor/UI tests.
- Update this file and [AGENTS.md](../AGENTS.md).

## Special cases to preserve

- Preset name: twelve characters. Treat it as a dedicated
  `PresetNameChar`/`PresetName` event, not a normal parameter.
- pfm3 detection: incoming version value `100` switches pfm2 -> pfm3, and
  copies Voices to PlayMode. Keep this in the processor/model.
- Voices/PlayMode and LFO KSync combo redirection rely on parameter
  adjacency/coupling. Keep this in the processor/model, not the codec.
- Push/pull become first-class events and processor methods:
  `Pfm2AudioProcessor::pushAll()` / `pullAll()`. The UI buttons call those
  methods; the dummy push/pull parameters are removed. Update
  `setStateInformation()` so it no longer uses the push parameter as a loop
  boundary.
- MIDI channel and pfm type remain normal `Pfm2Parameter`s with
  `Pfm2ParamId`. They are local settings and are not sent through the
  connection map.
- pfm2/pfm3 filtering stays in the processor/model.

## Threading

- Incoming events are delivered on the message thread.
- The connection may receive on a MIDI/transport thread, but it must marshal to
  the message thread before invoking the processor callback, as today.
- Outgoing sends come from the message thread (UI) and potentially the audio
  thread (notes). Keep host note forwarding separate; do not route it through
  the parameter connection in this refactor.

## Multi-instance

`Pfm2AudioProcessor` still holds a `SharedResourcePointer<Pfm2MidiDevice>`
([PluginProcessor.h:106](../src/PluginProcessor.h#L106)) for host-note
forwarding. A `SharedResourcePointer` makes JUCE create **one**
`Pfm2MidiDevice` for the whole process and share it across all plugin
instances. It owns the MIDI input/output ports, the device dialog and the
listener list; each processor's `MidiNrpnConnection` registers as a listener.
So all instances share one MIDI port and one device selection.

The `DeviceConnection` is **per processor**: each `Pfm2AudioProcessor` owns its
own `MidiNrpnConnection`
([PluginProcessor.cpp:70](../src/PluginProcessor.cpp#L70)), which uses the
shared `Pfm2MidiDevice` for the actual MIDI port. The port and device selection
stay shared; only the per-processor event routing is local.

## Open architecture questions

All resolved. The implemented result is described below.

## After implementation

> The sections above are the design record and the pre-migration flow. This
> section describes the code that is actually in place and what a transport
> replacement would touch.

### The classes

| Piece | Responsibility |
| --- | --- |
| [`DeviceEvent`](../src/Device/DeviceEvent.h#L24) | Transport-neutral message: a `Type` ([`ParameterValue`, `PresetNameChar`, `Version`, `PushAll`, `PullAll`](../src/Device/DeviceEvent.h#L26)), a `Pfm2ParamId` and an `int rawValue`. |
| [`DeviceConnection`](../src/Device/DeviceConnection.h#L26) | Narrow two-way interface: [`send()`](../src/Device/DeviceConnection.h#L31), [`setEventCallback()`](../src/Device/DeviceConnection.h#L32), `open()`, `close()`, `isOpen()`, `getDeviceDescription()`, [`selectDevice()`](../src/Device/DeviceConnection.h#L38). |
| [`MidiNrpnConnection`](../src/Midi/MidiNrpnConnection.h#L26) | The only live implementation. Uses the shared `Pfm2MidiDevice` port, reads the current pfm type and MIDI channel, maps `Pfm2ParamId` to NRPN and back, and marshals incoming events to the message thread. |
| [`NrpnParamMap`](../src/Midi/NrpnParamMap.h#L26) | The only source of NRPN numbers: [`nrpnForParam()`](../src/Midi/NrpnParamMap.cpp#L26) and [`paramIdForNrpn()`](../src/Midi/NrpnParamMap.cpp#L50). Also owns the pfm2/pfm3 shared slots ([`paramIdForPfmType()`](../src/Midi/NrpnParamMap.cpp#L73)) and the active/inactive filter ([`isActive()`](../src/Midi/NrpnParamMap.cpp#L93)). |
| [`NrpnCodec`](../src/Midi/NrpnCodec.h#L26) | The only source of CC 99/98/6/38 framing: [`encode()`](../src/Midi/NrpnCodec.cpp#L20) writes the four CCs, [`decode()`](../src/Midi/NrpnCodec.cpp#L41) assembles them and only emits on CC 38. |
| [`Pfm2MidiDevice`](../src/Pfm2MidiDevice.h#L28) | The process-wide OS MIDI port. It is still used by `processBlock()` for host notes, outside the parameter connection. |
| [`FakeDeviceConnection`](../tests/FakeDeviceConnection.h#L27) | Test double: records `send()` calls and lets a test inject events through the stored callback. |

The UI, [`Pfm2Parameter`](../src/Pfm2Parameter.h#L33) and
[`Pfm2ParameterModel`](../src/Pfm2ParameterModel.h#L29) contain no NRPN wire
logic; they talk in `Pfm2ParamId` and real values. `Pfm2Parameter` still holds a
`Pfm2AudioProcessor*` and calls back into it (`setValue()` →
`hostUpdatedParameter()`, `setRealValue()` → `onParameterUpdated()`). That is a
parameter→processor callback, not a transport dependency; replacing it with a
listener is optional cleanup.

### Where the boundary is

From top to bottom:

1. **UI** ([`src/UI`](../src/UI/)): widgets and panels call high-level
   `Pfm2Parameter` / `Pfm2AudioProcessor` methods. The editor never sees a
   `DeviceConnection`.
2. **Processor event router**: [`Pfm2AudioProcessor`](../src/PluginProcessor.h#L40)
   turns parameter changes into outgoing `DeviceEvent`s and turns incoming
   `DeviceEvent`s into parameter/model updates. For parameter traffic it never
   builds or parses a `MidiMessage`.
3. **Parameter layer**: [`Pfm2Parameter`](../src/Pfm2Parameter.h#L33) stores a
   real value and a `Pfm2ParamId`; [`Pfm2ParameterModel`](../src/Pfm2ParameterModel.h#L29)
   owns the parameters and the [`paramIndexById` / `paramIndexByIdPfm3`](../src/Pfm2ParameterModel.h#L65-L66)
   maps.
4. **Connection interface**: [`DeviceConnection`](../src/Device/DeviceConnection.h#L26).
5. **NRPN adapter**: `MidiNrpnConnection` + `NrpnParamMap` + `NrpnCodec`.
6. **OS transport**: the shared `Pfm2MidiDevice`.

The model still needs `NrpnParamMap::paramIdForPfmType()` and
`NrpnParamMap::isActive()` to resolve shared pfm2/pfm3 slots and to filter the
preset state. Those are firmware-version rules, not NRPN wire rules; the wire
part of the map is `nrpnForParam()` / `paramIdForNrpn()`.

### Value and address encoding

`DeviceEvent::rawValue` is the **firmware parameter value**, not the wire
bytes. [`Pfm2Parameter::getNrpnValue()`](../src/Pfm2Parameter.h#L60) computes
`(value - min + bias) * valueMultiplier` and
[`getValueFromNrpn()`](../src/Pfm2Parameter.h#L73) reverses it. That conversion
belongs to the device value model, so it stays when the transport changes. The
`Nrpn` in the method names is historical; `rawValue` is transport-neutral.

The address split is:

- `Pfm2ParamId` (for example [`ALGO`](../src/Pfm2ParamIds.h#L15),
  [`VOICE`](../src/Pfm2ParamIds.h#L17),
  [`PlayModePfm3`](../src/Pfm2ParamIds.h#L270)) is the logical parameter.
- `NrpnParamMap` translates it to the preenFM2/preenFM3 NRPN address for the
  current `pfmType`.
- `NrpnCodec` translates that address and value into four CC messages.

### Example 1: Algo, a plain parameter

Algo is `Pfm2ParamIds::ALGO`
([`Pfm2ParamIds.h:15`](../src/Pfm2ParamIds.h#L15)), NRPN `0` on both firmwares.
Its parameter is declared with multiplier `1` and minimum `1`, so `rawValue =
realValue - 1` and `realValue = rawValue + 1`
([`Pfm2ParameterModel.cpp:60`](../src/Pfm2ParameterModel.cpp#L60)).

**Received NRPN 0 -> UI**

1. `MidiInput` delivers CC 99/98/6/38 to
   [`Pfm2MidiDevice::handleIncomingMidiMessage()`](../src/Pfm2MidiDevice.cpp#L253),
   which fans the message out to its listeners.
2. [`MidiNrpnConnection::handleIncomingMidiMessage()`](../src/Midi/MidiNrpnConnection.cpp#L96)
   checks the channel, then calls
   [`NrpnCodec::decode()`](../src/Midi/NrpnCodec.cpp#L41). The codec returns a
   value only on CC 38.
3. The connection maps the NRPN address with
   [`NrpnParamMap::paramIdForNrpn()`](../src/Midi/NrpnParamMap.cpp#L50),
   building `DeviceEvent{ParameterValue, ALGO, rawValue}`. It posts the event to
   the message thread with the stored callback.
4. [`Pfm2AudioProcessor::handleDeviceEvent()`](../src/PluginProcessor.cpp#L300)
   sees no preset-name/version special case, finds the parameter through
   [`paramIndexById`](../src/Pfm2ParameterModel.h#L65), and calls
   [`applyIncomingParameterValue()`](../src/PluginProcessor.cpp#L342).
5. That method converts raw to real with `getValueFromNrpn()`, handles the
   combo redirection when the value is outside the parameter range, stores the
   value with [`setValueFromNrpn()`](../src/Pfm2Parameter.cpp#L35), notifies the
   host, and calls
   [`parameterUpdatedForUI()`](../src/PluginProcessor.cpp#L235).
6. `parameterUpdatedForUI()` inserts the component name into
   [`parametersToUpdate`](../src/PluginEditor.h#L54). The editor timer
   [`timerCallback()`](../src/PluginEditor.cpp#L78) swaps the set and calls
   [`MainTabs::updateUI()`](../src/UI/MainTabs.cpp#L280).
7. The panels update their sliders with
   [`updateSliderFromParameter()`](../src/UI/PanelOfComponents.h#L56), which
   uses `dontSendNotification`, so the UI refresh does not echo back to the
   device.

**Sent UI change -> NRPN 0**

1. A slider, envelope or step-sequencer calls
   [`Pfm2Parameter::setRealValue()`](../src/Pfm2Parameter.cpp#L40), for example
   [`PanelOfComponents.h:165`](../src/UI/PanelOfComponents.h#L165).
2. `setRealValue()` calls
   [`Pfm2AudioProcessor::onParameterUpdated()`](../src/PluginProcessor.cpp#L378).
3. For a normal parameter, that builds `DeviceEvent{ParameterValue, ALGO,
   getNrpnValue()}` and calls `connection->send()`.
4. [`MidiNrpnConnection::send()`](../src/Midi/MidiNrpnConnection.cpp#L33) maps
   the ID with [`NrpnParamMap::nrpnForParam()`](../src/Midi/NrpnParamMap.cpp#L26)
   (returning early if the ID is inactive for the current `pfmType`) and calls
   [`NrpnCodec::encode()`](../src/Midi/NrpnCodec.cpp#L20).
5. The encoded buffer goes to
   [`Pfm2MidiDevice::sendBlockOfMessagesNow()`](../src/Pfm2MidiDevice.cpp#L107).

Host automation enters at
[`Pfm2Parameter::setValue()`](../src/Pfm2Parameter.cpp#L27), which calls
[`hostUpdatedParameter()`](../src/PluginProcessor.cpp#L279) and then the same
`connection->send()`. Push-all is
[`pushAll()`](../src/PluginProcessor.cpp#L405) ->
[`flushAllParametersToDevice()`](../src/PluginProcessor.cpp#L244): it sends the
preset name first, then one `ParameterValue` event per active parameter.
`pullAll()` ([`PluginProcessor.cpp:409`](../src/PluginProcessor.cpp#L409))
sends a single `PullAll` event.

### Example 2: Voices / Play Mode, a shared NRPN slot

NRPN `2` is Voices on preenFM2 and Play Mode on preenFM3
([`NrpnParamMap.cpp:22`](../src/Midi/NrpnParamMap.cpp#L22)). The two logical
parameters are [`VOICE`](../src/Pfm2ParamIds.h#L17) and
[`PlayModePfm3`](../src/Pfm2ParamIds.h#L270).

- Incoming: `paramIdForNrpn(2, pfmType)` returns `VOICE` for pfm2 and
  `PlayModePfm3` for pfm3. `handleDeviceEvent()` then picks `paramIndexById` or
  `paramIndexByIdPfm3` for the lookup.
- Outgoing: `nrpnForParam()` returns `2` for `VOICE` only when `pfmType == 1`
  and for `PlayModePfm3` only when `pfmType == 2`. For the other firmware it
  returns `-1`, and `MidiNrpnConnection::send()` drops the event. That is why
  both parameters can exist in the model without both being sent.
- The same mechanism covers NRPN `216` (Play Mode pfm2 vs Glide Type pfm3) and
  the pfm3-only `IM6` / `IM6_Velocity` slots.
- When the incoming value does not fit the parameter (combo neighbours, for
  example LFO KSync), `applyIncomingParameterValue()` redirects it to the
  previous parameter. Preset conversion uses the same rule through
  [`setParameterWithPfm2ParamId()`](../src/Pfm2ParameterModel.cpp#L517).

### Example 3: preset name and version, not parameters

- Preset name: NRPN `228..239` map to
  [`PresetNameChar1..12`](../src/Pfm2ParamIds.h#L219). The connection tags them
  `PresetNameChar` instead of `ParameterValue`; `handleDeviceEvent()` updates
  `parameterModel.presetName` and the editor label. `sendPresetNameToDevice()`
  ([`PluginProcessor.cpp:417`](../src/PluginProcessor.cpp#L417)) emits twelve
  `PresetNameChar` events, zero-padded.
- Version: NRPN `219` maps to [`VERSION`](../src/Pfm2ParamIds.h#L218). The
  connection tags it `Version`; `handleDeviceEvent()` checks raw `100` on a
  pfm2 session, switches the model to pfm3, and copies Voices to Play Mode.
  This is the one firmware-protocol special case that stays in the processor.

### Replacing NRPN/MIDI with another device

**Stays unchanged**

- The UI, panels and editor timer.
- `Pfm2Parameter`, `Pfm2ParameterModel`, `Pfm2ParamId`, and the preset/bank
  tools (`PfmPreset` does not open MIDI).
- `DeviceEvent` and the processor's event handling, including preset name,
  version detection, push/pull and the pfm2/pfm3 slot rules.
- The raw-value scale, unless the new device uses a different value scale.

**What to do**

1. Implement a new [`DeviceConnection`](../src/Device/DeviceConnection.h#L26)
   subclass for the transport (serial, USB, WebSocket, file, simulator...).
   It only needs to implement the seven virtual methods.
2. Map `Pfm2ParamId` to the new device's addresses inside that adapter. If the
   device is not NRPN, add a map like `NrpnParamMap`, or split the wire half of
   `NrpnParamMap` out and keep `paramIdForPfmType()` / `isActive()` for the
   model's pfm2/pfm3 logic. `NrpnParamMap::bankIndex()` is currently unused; the
   bank layout is the packed `FlashSynthParams` order.
3. Incoming: decode the transport into `DeviceEvent`s and invoke the stored
   callback on the message thread. Outgoing: turn each `DeviceEvent` into
   frames and send them. If the device uses a different raw scale, convert in
   the adapter; the processor and `Pfm2Parameter` should not learn it.
4. Wire the adapter in at the single construction point. The processor
   constructor creates the default in the `else` branch at
   [`PluginProcessor.cpp:74`](../src/PluginProcessor.cpp#L74): replace that
   fallback with a factory/selection, or inject the connection from
   `createPluginFilter()`
   ([`PluginProcessor.cpp:437`](../src/PluginProcessor.cpp#L437)) or the
   standalone entry point. A runtime transport choice belongs there, not in
   the UI code.
5. Keep the device-selection indirection:
   [`choseNewMidiDevice()`](../src/PluginProcessor.cpp#L431) already forwards to
   [`DeviceConnection::selectDevice()`](../src/Midi/MidiNrpnConnection.cpp#L91).
   Rename the button/label if it is no longer MIDI, and use
   `getDeviceDescription()` if the UI should show the transport.
6. Host notes: [`processBlock()`](../src/PluginProcessor.cpp#L156) still sends
   notes through `Pfm2MidiDevice`, outside the parameter connection. If the new
   device carries notes, that path needs a second interface or new
   `DeviceEvent` types; `DeviceConnection` is deliberately parameters-only
   today.
7. Lifecycle and threading: `MidiNrpnConnection` starts listening in its
   constructor and removes itself in the destructor; `open()` / `close()` are
   currently no-ops and the processor does not call them. A new adapter can
   follow the same pattern, or the processor should start calling
   `open()`/`close()`. In either case, marshal incoming events to the message
   thread and protect `send()` (UI thread, and the audio-thread note path if it
   is ever routed through the connection).
8. Tests: reuse [`FakeDeviceConnection`](../tests/FakeDeviceConnection.h#L27)
   for processor tests ([`ProcessorTests.cpp:48`](../tests/ProcessorTests.cpp#L48))
   and add a transport-level test for the new adapter.

If NRPN/MIDI is removed entirely, delete `MidiNrpnConnection` and `NrpnCodec`
and the wire half of `NrpnParamMap`; keep the logical pfm2/pfm3 mapping used by
the model and presets. Remove `Pfm2MidiDevice` and the note path only if the new
device also owns host notes.

One naming item remains: `Pfm2Parameter::getNrpnValue()` /
`getValueFromNrpn()` still carry the NRPN name while computing the device raw
value. Renaming them to `getRawValue()` / `getValueFromRaw()` would make the
remaining independence explicit.
