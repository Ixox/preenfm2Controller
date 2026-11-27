juce_add_console_app(preenfmNrpnCodecTests
    PRODUCT_NAME "preenfmNrpnCodecTests"
)

juce_generate_juce_header(preenfmNrpnCodecTests)

target_sources(preenfmNrpnCodecTests
    PRIVATE
        NrpnCodecTests.cpp
        ${PFM_ROOT}/src/Midi/NrpnCodec.cpp
        ${PFM_ROOT}/src/Midi/NrpnParamMap.cpp
)

target_include_directories(preenfmNrpnCodecTests
    PRIVATE
        ${PFM_ROOT}/src
)

target_link_libraries(preenfmNrpnCodecTests
    PRIVATE
        juce::juce_audio_basics
        juce::juce_core
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)

add_test(NAME NrpnCodec COMMAND preenfmNrpnCodecTests)

juce_add_console_app(preenfmProcessorTests
    PRODUCT_NAME "preenfmProcessorTests"
    VERSION ${PROJECT_VERSION}
)

juce_generate_juce_header(preenfmProcessorTests)

target_sources(preenfmProcessorTests
    PRIVATE
        ProcessorTests.cpp
        FakeDeviceConnection.h
        ${PFM_PLUGIN_SOURCES}
)

target_include_directories(preenfmProcessorTests
    PRIVATE
        ${PFM_ROOT}/src
)

target_compile_definitions(preenfmProcessorTests
    PRIVATE
        "JucePlugin_Name=\"preenfm Editor\""
        JucePlugin_WantsMidiInput=1
        JucePlugin_ProducesMidiOutput=1
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

target_link_libraries(preenfmProcessorTests
    PRIVATE
        juce::juce_audio_utils
        juce::juce_gui_extra
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)

add_test(NAME Processor COMMAND preenfmProcessorTests)