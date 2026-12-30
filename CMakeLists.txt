cmake_minimum_required(VERSION 3.22)

set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "")
set(CMAKE_OSX_ARCHITECTURES "arm64" CACHE STRING "")

project(GumballVoiceII VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_PLUGIN "Build the AU plugin (needs macOS)" ON)

# 音の部分は JUCE に依存しないので、どの環境でも単独でテストできる
enable_testing()
add_executable(ToneTest Tests/ToneTest.cpp)
target_include_directories(ToneTest PRIVATE Source)
add_test(NAME ToneTest COMMAND ToneTest)

if(BUILD_PLUGIN)
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 9.0.7
        GIT_SHALLOW ON)
    FetchContent_MakeAvailable(JUCE)

    # 4文字のコードを変えると Logic が別のプラグインとして扱うので変更しないこと
    juce_add_plugin(GumballVoiceII
        COMPANY_NAME "Gumball works"
        BUNDLE_ID com.gumballworks.gumballvoice2
        PLUGIN_MANUFACTURER_CODE Gmbl
        PLUGIN_CODE Gvc2
        FORMATS AU
        PRODUCT_NAME "GumballVoice II"
        IS_SYNTH TRUE
        NEEDS_MIDI_INPUT TRUE
        AU_MAIN_TYPE kAudioUnitType_MusicDevice)

    target_sources(GumballVoiceII PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp)

    target_compile_definitions(GumballVoiceII PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0)

    target_link_libraries(GumballVoiceII
        PRIVATE
            juce::juce_audio_utils
        PUBLIC
            juce::juce_recommended_config_flags
            juce::juce_recommended_warning_flags)
endif()
