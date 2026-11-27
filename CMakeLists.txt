cmake_minimum_required(VERSION 3.22)

project(preenfm2Controller VERSION 3.2.0 LANGUAGES C CXX)

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "${CMAKE_BINARY_DIR}"
        CACHE PATH "Default install prefix (staged in the build tree)" FORCE)
endif()

include(GNUInstallDirs)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PFM_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

set(JUCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../JUCE-9" CACHE PATH "Path to the JUCE source tree")

if(NOT EXISTS "${JUCE_PATH}/modules")
    message(FATAL_ERROR "JUCE_PATH does not point to a JUCE tree: ${JUCE_PATH}")
endif()

add_subdirectory("${JUCE_PATH}" JUCE)

include(cmake/Sources.cmake)

option(PFM_BUILD_TESTS "Build headless NRPN codec tests" OFF)

add_subdirectory(src)

if(PFM_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

set(PFM_INSTALL_DEPS preenfmEditor_Standalone preenfmEditor_VST3)
if(APPLE)
    list(APPEND PFM_INSTALL_DEPS preenfmEditor_AU)
endif()

add_custom_target(install-pfm
    COMMAND ${CMAKE_COMMAND} --install "${CMAKE_BINARY_DIR}" --component pfm
    DEPENDS ${PFM_INSTALL_DEPS}
    COMMENT "Installing pfm artefacts to ${CMAKE_INSTALL_PREFIX}"
)
