# CMake reminder

Build configuration lives in [CMakeLists.txt](../CMakeLists.txt),
[src/CMakeLists.txt](../src/CMakeLists.txt), and the shared source list
in [cmake/Sources.cmake](../cmake/Sources.cmake). The full
standalone app entry point and bank tools live in `src/Standalone/`.

## Targets

| Target | What it is |
|---|---|
| `preenfmEditor` | Shared-code static library (plugin common sources) |
| `preenfmEditor_Standalone` | Full editor app (bank tools) |
| `preenfmEditor_VST3` | VST3 plugin |
| `preenfmEditor_All` | JUCE aggregate target for all plugin formats |
| `preenfmEditor_vst3_helper` | JUCE VST3 manifest/moduleinfo helper |
| `install-pfm` | Builds and stages our artefacts into `build/` |
| `install`, `install/local`, `install/strip` | Standard CMake install targets |
| `all`, `clean` | Standard CMake targets |

## Listing targets

```sh
# Works for Makefile and Ninja generators
cmake --build build --target help

# Makefile generator only
make -C build help

# Ninja generator only
ninja -C build -t targets

# Filter to this project
cmake --build build --target help | grep -Ei 'preenfm|Preenfm|install'
```

## Build and stage

```sh
cmake -S . -B build -DJUCE_PATH=../JUCE-9 -DCMAKE_BUILD_TYPE=Release

cmake --build build --target preenfmEditor_Standalone -j"$(nproc)"
cmake --build build --target preenfmEditor_VST3 -j"$(nproc)"

# Build and stage only the application artefacts
cmake --build build --target install-pfm
```

`install-pfm` uses the `pfm` install component, so it stages only our files,
not JUCE's headers. A fresh build defaults `CMAKE_INSTALL_PREFIX` to the build
directory, producing:

```text
build/bin/pfmEditor
build/lib/vst3/pfmEditor.vst3
build/share/icons/hicolor/177x177/apps/pfmEditor.png
```

Plain `make` in `build` builds `all`; it does not install.
