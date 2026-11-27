# AGENTS.md

Guidance for AI coding agents working in this repository.

## Project

Cross-platform software editor for the **preenFM2** and **preenFM3** sound
modules, built with **JUCE 9** in C++17. It is not a synth: it edits a preset
over **MIDI NRPN** and reads/writes the preenFM preset formats.

- `src/` — JUCE audio-plugin target (VST3, AU on macOS, Standalone). This is
  where all shared logic lives. The full standalone app
  entry point, bank-file tools and custom window live in
  `src/Standalone/`.
- `docs/` — screenshots referenced by `README.md`, plus the migration plan and
  CMake reminder.
- `iconpfm2Ed.PNG` — application icon.

One CMake project (`CMakeLists.txt`) with the `preenfmEditor` plugin target;
its `Standalone` format is the full editor app (`pfmEditor`). Version `3.2.0`
lives in the root `project()` and is inherited by the `juce_add_plugin` call.

## Build

CMake is the only build system. It requires CMake 3.22+, a C++17 compiler,
and a JUCE 9 tree. `JUCE_PATH` defaults to `../JUCE-9`.

```sh
cmake -S . -B build -DJUCE_PATH=../JUCE-9 -DCMAKE_BUILD_TYPE=Release

# Full editor app (bank tools) and VST3 plugin
cmake --build build --target preenfmEditor_Standalone -j"$(nproc)"
cmake --build build --target preenfmEditor_VST3 -j"$(nproc)"
```

- Target outputs:
  `preenfmEditor_Standalone` → `build/src/preenfmEditor_artefacts/Release/Standalone/pfmEditor`;
  `preenfmEditor_VST3` → `build/src/preenfmEditor_artefacts/Release/VST3/pfmEditor.vst3`.
- `install-pfm` builds and stages the artefacts into `build/bin`,
  `build/lib/vst3`, and `build/share/icons/...`. A fresh build defaults
  `CMAKE_INSTALL_PREFIX` to the build tree; use `-DCMAKE_INSTALL_PREFIX=...`
  to stage elsewhere.
- `AU` is added to the plugin formats on macOS. Linux needs ALSA and
  freetype2; WebKit and curl are disabled (`JUCE_WEB_BROWSER=0`,
  `JUCE_USE_CURL=0`).
- See `docs/cmake_reminder.md` for the full target list and listing commands.

## Verifying changes

- A clean compile is the main machine-checkable signal. Optional headless
  tests can be built with `-DPFM_BUILD_TESTS=ON` and run with
  `ctest --test-dir build`; they do not need hardware. They cover the NRPN
  codec (`NrpnCodecTests.cpp`) and the processor event flow
  (`ProcessorTests.cpp`, using `tests/FakeDeviceConnection.h`). Everything
  else still requires a real preenFM2/preenFM3 over MIDI.
- Trust the compiler, not the editor/LSP. JUCE includes are resolved through
  CMake's generated `JuceHeader.h` and build tree; a bare LSP will report
  missing `JuceHeader.h` and JUCE types.
- Deprecation noise is expected: the code still contains JUCE 4-era APIs
  (`ScopedPointer`, `AudioSampleBuffer`, `AudioProcessor::setParameter`).
  The old `JUCE_NO_DEPRECATION_WARNINGS` override was removed with the
  standalone fork.
- Hardware-facing verification: open the editor, select the MIDI device and
  channel, then check Push/Pull and a few controls against the module. NRPN is
  the only transport; there is no simulator.

## Working style

- When unsure whether something matters (a warning, a UI regression, a preset
  compatibility break), stop and ask. Do not spend a lot of time investigating
  without confirmation.
- If the user asks a question, do not change code. Answer and wait for an
  explicit "Go" before editing.
- Prefer minimal, targeted changes. Do not refactor or over-engineer.

## Code conventions

- **Generated panels:** `MainTabs`, `PanelEngine`, `PanelModulation`,
  `PanelArpAndFilter`, and the envelope/step-sequencer widgets originated from
  the Projucer. Keep the generated layout code stable.
- **Member naming:** class members use a trailing `_` (`componentName_`,
  `audioProcessor_`); parameters and locals have no suffix. `-Wshadow` is
  enabled, so keep it that way. `Component::componentName` is a JUCE base
  member — rename the parameter, not the member, when shadowing it.
- **Numeric types:** use `float` for project values (matches
  `FlashSynthParams`); cast JUCE `double` values at the boundary. Never compare
  floating-point values with `==`/`!=`: use `juce::approximatelyEqual` for
  continuous values and `juce::roundToInt`/int comparisons for discrete ones.
- **Every UI control maps to a parameter by exact name.** Panels look up
  `Pfm2Parameter` with `component->getName()` (see
  `src/UI/PanelOfComponents.h`). Renaming a component without
  renaming the matching parameter silently breaks UI updates.
- Parameters are created once by `Pfm2ParameterModel::buildParameters()`
  (`src/Pfm2ParameterModel.cpp:44`); `Pfm2AudioProcessor` registers them with
  `addParameter()` in its constructor (`src/PluginProcessor.cpp:25`). The same
  model is used by `PfmPreset` for bank tools, so it must not depend on the
  processor or open MIDI. Each `Pfm2Parameter` takes
  `(name, Pfm2ParamId, valueMultiplier, min, max, default)`; use `setOldName()`
  for XML backward compatibility and `setSendRealValue()`/`setBias()` for the
  handful of special encodings.
- Register the parameter index in `paramIndexById[]` for preenFM2 and
  `paramIndexByIdPfm3[]` when the preenFM3 encoding differs. A single logical
  NRPN can have two UI parameters (Voices vs Play Mode, Glide Type vs Play
  Mode); their IDs are `Pfm2ParamIds::VOICE`/`PlayModePfm3` and
  `Pfm2ParamIds::PlayModePfm2`/`GlideTypePfm3`. Keep both maps and
  `NrpnParamMap` consistent.
- Device parameter IDs live in `src/Pfm2ParamIds.h`; NRPN wire addresses and
  the pfm2/pfm3 translation live in `src/Midi/NrpnParamMap.{h,cpp}`. Add new
  IDs there and in the map, not as raw numbers.
- Use `float` for stored parameters; the on-disk preset format is a packed
  `FlashSynthParams` of floats (see `src/Standalone/pfmPreset.h`). Do not change
  field order or sizes without a conversion/compatibility plan.
- Match the surrounding style (tabs in `src`, 4 spaces in newer
  files). Do not add comments unless they explain non-obvious protocol or
  hardware behaviour.
- No dynamic allocation in the audio path; `processBlock()` only forwards MIDI.
- `src/UI/png/AlgoPNG.*` is generated binary data; do not hand-edit
  it.

## preenFM2 vs preenFM3

Both firmwares are supported from the same code and preset. `pfmType` is
`1` = preenFM2, `2` = preenFM3.

- The module type is detected from the preset's `engine2.patchVersion` LSB
  (`src/Standalone/pfmPreset.cpp:227`); an odd value means preenFM3. A received
  `PREENFM2_NRPN_VERSION` value of `100` also switches to preenFM3
  (`src/PluginProcessor.cpp:916`).
- preenFM2 has **5** modulation indices; preenFM3 has **6**. The sixth uses the
  `nrpmIndexPfm3` slot.
- preenFM2 uses **Voices** + **Play Mode pfm2**; preenFM3 uses **Play Mode
  pfm3** only. They share NRPN slots, so never send both.
- **Unison** exists on both, but preenFM2 unison needs `voices > 1`; preenFM3
  enables spread/detune from the play mode. Keep the enable/disable logic in
  `PanelEngine::enableComponents()` in sync.
- Matrix **source** and **destination** lists are separate per firmware. Entries
  carry a `preenfmTarget` (`PROPERTY_PREENFM2`/`PROPERTY_PREENFM3`) and are
  filtered in `PanelModulation.cpp`; `--…` entries are shown but disabled.
- Do not leak preenFM3-only parameters into the preenFM2 UI (or vice versa).
  The type combo in `MainTabs` rebuilds all panels.

## Presets and bank files

- A preset is a JUCE XML state blob (`PreenFM2AppStatus`) written by
  `getStateInformation()`; a raw firmware preset/bank entry is
  `FlashSynthParams` (1024 bytes).
- A `.pfm2`/`.pfm3` **bank** is 128 × 1024 bytes. Bank tools are in
  `src/Standalone/pfmPreset.cpp`: folder → bank, bank → folder, and reordering
  (`ReorderingComponent`). Names are 12 chars + NUL.
- `updateDefaultValuesForOldPreset()` back-fills fields missing from old
  presets. Preserve this path when touching defaults.
- The standalone **Options** menu exposes those tools; it is guarded by
  `sizeof(float) == 4`.
- Per-user XML lists (`sources.xml`, `dest.xml`, `filters.xml`) are generated on
  first run from `NameAndId` tables in the panels and stored under the app's
  `Application Support/preenfm2 Editor` folder (`ListProperty`). The "Reset
  settings" menu item deletes them. Keep the table order stable: IDs are
  persisted.

## MIDI / NRPN

- Transport is NRPN only: CC 99 (param MSB), 98 (param LSB), 6 (value MSB),
  38 (value LSB). `NrpnCodec` owns the wire framing; `NrpnParamMap`
  translates the wire address to a `Pfm2ParamId`. The processor never touches
  MIDI: it owns a `std::unique_ptr<DeviceConnection>` and exchanges
  `DeviceEvent`s. `MidiNrpnConnection` (`src/Midi/MidiNrpnConnection.cpp`)
  implements the connection: `send()` (`:33`) encodes an event and
  `handleIncomingMidiMessage()` (`:96`) emits events on the message thread.
  Incoming events land in `handleDeviceEvent()` (`src/PluginProcessor.cpp:300`).
  The processor constructor accepts an optional `std::unique_ptr<DeviceConnection>`
  so tests can inject `FakeDeviceConnection`; `createPluginFilter()` uses the
  default MIDI connection.
- `NrpnParamMap` owns the pfm2/pfm3 special cases. Local settings and commands
  use the firmware's top NRPN bank (MSB `127`): `16380` pfm type, `16381` MIDI
  channel, `16382` push, `16383` pull. Preset-name letters are `228..239`.
  Push/pull are processor methods (`pushAll()`/`pullAll()`), not parameters.
- `Pfm2MidiDevice` is shared across plugin instances via
  `SharedResourcePointer`; device names are persisted in a properties file.
  Each processor's `MidiNrpnConnection` registers as a listener, and
  `processBlock()` still forwards host notes through the same shared port.
  Do not open the MIDI port directly from UI code.
- The preenFM2 firmware's MIDI input ring is only 200 bytes
  (`usartBufferIn`). `flushAllParametersToDevice()` paces the dump and sends
  the preset name after the parameters; do not send a full preset in one
  burst or messages are dropped.
- Value encoding is `(value - min + bias) * valueMultiplier` for scaled
  parameters, or the raw value when `sendRealValue` is set. Getting this wrong
  shifts every parameter; test against the firmware's NRPN table.

## Documentation

- `README.md` — user-facing overview, screenshots, forum link, build notes.
- `docs/` — screenshots plus the migration plan and CMake reminder. Do not add
  generated images here unless the user asks.
- Version `3.2.0` lives in the root `CMakeLists.txt`; keep it in sync with
  `README`/release notes. `ProjectInfo::versionString` drives the UI version
  label.
- When changing behaviour, update this file if it would otherwise mislead the
  next agent.

### Markdown links in `docs/`

When a Markdown file under `docs/` references a source file and line, use a
relative Markdown link with a GitHub-style line anchor:

```markdown
[PluginProcessor.cpp:26](../src/PluginProcessor.cpp#L26)
[PluginProcessor.cpp:26-30](../src/PluginProcessor.cpp#L26-L30)
```

Every mention of code must be a link:

- A function, class, enum or macro links to its definition line, for example
  `[send()](../src/Midi/MidiNrpnConnection.cpp#L33)`.
- An external file (`.h`, `.cpp`, `.c`, script) links to the file without an
  anchor, for example `[Pfm2ParamIds.h](../src/Pfm2ParamIds.h)`.
- When a list or table enumerates many files, do not link each item. Put one
  relative link on the list heading or lead-in to the directory, for example
  `[…] ([src/](../src/))`, and leave the rows as inline
  code.

Do not use bare `path:line`, absolute paths, `file://`, `vscode://`, or
`command:` URIs; they do not work in the documentation viewer. The path is
relative to the Markdown file, so files in `docs/` use `../`.

In chat/TUI replies, use inline code with a repo-root-relative `./` path and a
colon line number, for example `./src/PluginProcessor.cpp:26`. Bold
and italic paths also work, but inline code is the convention because it is
visibly distinct and remains clickable. Do not use Markdown link syntax in the
TUI; it renders the target in parentheses.

## Git

- Never create commits. The user commits themselves; an explicit request does
  not change this.
- Never amend or force-push.
- Do not commit build outputs (`build/`), `.DS_Store`, `xcuserdata/`,
  `*.vcxproj.user`, editor backups (`*~`), or binaries.
- Do not commit secrets or keys.
