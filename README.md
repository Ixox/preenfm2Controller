# preenfm software editor

You'll find here the source code of the software editor for the preenfm sound module (version 2 & 3). <br />
It's using the great [JUCE library](https://www.juce.com/discover).

There are compiled versions for macOS and Windows [here](https://github.com/Ixox/preenfm2Controller/releases).  

## Building from source

Requires CMake 3.22+, a C++17 compiler, and JUCE 9.

```sh
cmake -S . -B build -DJUCE_PATH=../JUCE-9 -DCMAKE_BUILD_TYPE=Release

cmake --build build --target preenfmEditor_Standalone -j"$(nproc)"   # full editor app
cmake --build build --target preenfmEditor_VST3 -j"$(nproc)"
```

`cmake --build build --target install-pfm` stages the binaries in `build/bin`,
the VST3 bundle in `build/lib/vst3`, and the icon in `build/share/icons/...`.

To start, follow these steps : 

<br />
<img src="docs/toStart.PNG" width="600" />
<br />
<br />
If you have any questions or suggestions, please use the preenfm forum.  
This thread should be the one :   
http://ixox.fr/forum/index.php?topic=69349.0
<br />
<br />


# Screenshots

<br />
<img src="docs/pfmEditor3_Engine.PNG"  />
<br />
<br />
<img src="docs/pfmEditor3_Modulation.PNG"/>
<br />
<br />
<img src="docs/pfmEditor3_Arp.PNG"  />
<br />
<br />
<img src="docs/pfmEditor3_Organize.PNG" />
<br />
<br />
<br />

