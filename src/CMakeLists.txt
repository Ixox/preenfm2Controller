set(PFM_PLUGIN_FORMATS Standalone VST3)
if(APPLE)
    list(APPEND PFM_PLUGIN_FORMATS AU)
endif()

juce_add_plugin(preenfmEditor
    PRODUCT_NAME "pfmEditor"
    PLUGIN_NAME "preenfm Editor"
    PLUGIN_MANUFACTURER_CODE Ixox
    PLUGIN_CODE IxPF
    BUNDLE_ID "com.ixox.preenfmEditor"
    COMPANY_NAME "Xavier Hosxe"
    COMPANY_WEBSITE "http://github.com/Ixox"
    DESCRIPTION "preenfm preset editor"
    VERSION ${PROJECT_VERSION}
    FORMATS ${PFM_PLUGIN_FORMATS}
    IS_MIDI_EFFECT TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    NEEDS_WEB_BROWSER FALSE
    NEEDS_CURL FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    ICON_BIG "${PFM_ROOT}/iconpfm2Ed.PNG"
    ICON_SMALL "${PFM_ROOT}/iconpfm2Ed.PNG"
)

juce_generate_juce_header(preenfmEditor)

target_sources(preenfmEditor
    PRIVATE
        ${PFM_PLUGIN_SOURCES}
)

target_sources(preenfmEditor_Standalone
    PRIVATE
        Standalone/Main.cpp
        Standalone/pfm2Window.cpp
        Standalone/pfm2Window.h
        Standalone/pfmPreset.cpp
        Standalone/pfmPreset.h
        Standalone/ReorderingComponent.cpp
        Standalone/ReorderingComponent.h
)

target_compile_definitions(preenfmEditor_Standalone
    PRIVATE
        JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1
)

target_link_libraries(preenfmEditor_Standalone
    PRIVATE
        juce::juce_audio_plugin_client
)

target_compile_definitions(preenfmEditor
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(preenfmEditor
    PRIVATE
        juce::juce_audio_utils
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

install(TARGETS preenfmEditor_Standalone
    BUNDLE DESTINATION .
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
    COMPONENT pfm)

if(APPLE)
    install(TARGETS preenfmEditor_VST3
        BUNDLE DESTINATION "${CMAKE_INSTALL_LIBDIR}/vst3"
        COMPONENT pfm)
    install(TARGETS preenfmEditor_AU
        BUNDLE DESTINATION "${CMAKE_INSTALL_LIBDIR}/Audio/Plug-Ins/Components"
        COMPONENT pfm)
elseif(WIN32)
    install(TARGETS preenfmEditor_VST3
        RUNTIME DESTINATION "${CMAKE_INSTALL_LIBDIR}/vst3"
        COMPONENT pfm)
else()
    install(DIRECTORY "${CMAKE_BINARY_DIR}/src/preenfmEditor_artefacts/$<CONFIG>/VST3/pfmEditor.vst3"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/vst3"
        COMPONENT pfm)
endif()

install(FILES "${PFM_ROOT}/iconpfm2Ed.PNG"
    DESTINATION "${CMAKE_INSTALL_DATADIR}/icons/hicolor/177x177/apps"
    RENAME "pfmEditor.png"
    COMPONENT pfm)
