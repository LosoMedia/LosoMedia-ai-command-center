# Loso Relay agent - JUCE console app (DRAFT, see ../README.md)
cmake_minimum_required(VERSION 3.22)
project(LosoRelay VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use a local JUCE checkout with -DLOSO_JUCE_DIR=<path>, otherwise fetch the pinned tag.
set(LOSO_JUCE_DIR "" CACHE PATH "Path to a local JUCE checkout (optional)")
if(LOSO_JUCE_DIR)
  add_subdirectory(${LOSO_JUCE_DIR} JUCE EXCLUDE_FROM_ALL)
else()
  include(FetchContent)
  FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.4
    GIT_SHALLOW    ON)
  FetchContent_MakeAvailable(JUCE)
endif()

set(LOSO_COMMON_DEFS JUCE_USE_CURL=0 JUCE_WEB_BROWSER=0 JUCE_LOAD_CURL_SYMBOLS_LAZILY=0
                     JUCE_DISPLAY_SPLASH_SCREEN=0 JUCE_STANDALONE_APPLICATION=1)

juce_add_console_app(LosoRelay PRODUCT_NAME "LosoRelay")
target_sources(LosoRelay PRIVATE Source/Main.cpp Source/RelayCore.cpp)
target_compile_definitions(LosoRelay PRIVATE ${LOSO_COMMON_DEFS})
target_link_libraries(LosoRelay PRIVATE juce::juce_core juce::juce_cryptography
                      PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)

option(LOSO_RELAY_TESTS "Build unit tests" ON)
if(LOSO_RELAY_TESTS)
  juce_add_console_app(LosoRelayTests PRODUCT_NAME "LosoRelayTests")
  target_sources(LosoRelayTests PRIVATE Tests/RelayCoreTests.cpp Source/RelayCore.cpp)
  target_include_directories(LosoRelayTests PRIVATE Source)
  target_compile_definitions(LosoRelayTests PRIVATE ${LOSO_COMMON_DEFS})
  target_link_libraries(LosoRelayTests PRIVATE juce::juce_core juce::juce_cryptography
                        PUBLIC juce::juce_recommended_config_flags)
  enable_testing()
  add_test(NAME relay_core COMMAND LosoRelayTests)
endif()
