cmake_minimum_required(VERSION 3.15)

# MicVault — virtual microphone system (JUCE 9, WebView2 UI)
juce_add_plugin(MicVault
    COMPANY_NAME "NutsoSix"
    VERSION 2.1.0
    DESCRIPTION "64 studio and 64 stage microphones: model, pattern, axis, distance, tube and transformer color"
    PLUGIN_MANUFACTURER_CODE Noiz
    PLUGIN_CODE Mvlt
    FORMATS VST3 Standalone
    PRODUCT_NAME "MicVault"
    NEEDS_WEBVIEW2 TRUE
)

# ============================================
# CLAP FORMAT (opt-in — not enabled for this plugin)
# ============================================
option(MicVault_ENABLE_CLAP "Build MicVault in CLAP format" OFF)
if(MicVault_ENABLE_CLAP AND COMMAND clap_juce_extensions_plugin)
    clap_juce_extensions_plugin(TARGET MicVault
        CLAP_ID "com.noizefield.MicVault"
        CLAP_FEATURES audio-effect)
endif()

# CRITICAL: Embed web UI files into binary.
# webview-008: index.html is fully self-contained (all CSS/JS inline).
juce_add_binary_data(MicVault_WebUI
    SOURCES
        Source/ui/public/index.html
)

# Source files
target_sources(MicVault
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

# Include paths
target_include_directories(MicVault
    PRIVATE
        Source
)

# Required JUCE modules
target_link_libraries(MicVault
    PRIVATE
        MicVault_WebUI
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_plugin_client
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# CRITICAL: WebView2 compile definitions
target_compile_definitions(MicVault
    PUBLIC
        JUCE_WEB_BROWSER=1
        JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

# ============================================
# TESTS: every mic and every control, measured on the real processor
# ============================================
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Tests/MicVaultTests.cpp")
    juce_add_console_app(MicVaultTests PRODUCT_NAME "MicVaultTests")
    target_sources(MicVaultTests PRIVATE Tests/MicVaultTests.cpp)
    target_include_directories(MicVaultTests PRIVATE Source $<TARGET_PROPERTY:MicVault,INCLUDE_DIRECTORIES>)
    target_compile_definitions(MicVaultTests PRIVATE $<TARGET_PROPERTY:MicVault,COMPILE_DEFINITIONS>)
    target_link_libraries(MicVaultTests PRIVATE MicVault)
endif()
