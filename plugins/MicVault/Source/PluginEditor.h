#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_extra/juce_gui_extra.h>

#include <optional>

#include "PluginProcessor.h"
#include "ParameterIDs.hpp"

class MicVaultAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    MicVaultAudioProcessorEditor (MicVaultAudioProcessor&);
    ~MicVaultAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    MicVaultAudioProcessor& audioProcessor;

    // UI layout contract (from Design/v1-ui-map.json â€” do not improvise)
    static constexpr int    kPlateW      = 1000;               // authored width  (px, 62.5 cells @ 16px)
    static constexpr int    kPlateH      = 620;                // authored height (px, 38.75 cells @ 16px)
    static constexpr double kAspect      = (double) kPlateW / (double) kPlateH;
    static constexpr double kMinUiScale  = 0.5;
    static constexpr double kMaxUiScale  = 3.0;

    // Host-initiated resizes bypass ComponentBoundsConstrainer (known JUCE
    // trap). Re-assert the aspect so the webview can never letterbox.
    void snapWindowToAspect();

    // In-page resize grip state (apc-fit.js sends accumulated deltas)
    int gripStartW = 0;
    int gripStartH = 0;

    void setUiScaleAndSize (double s);

    // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
    // CRITICAL: Member Declaration Order (Prevents DAW Crashes)
    // Order: Relays â†’ WebView â†’ Attachments
    // â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•

    // 1. PARAMETER RELAYS FIRST (no dependencies, destroyed last)
    juce::WebSliderRelay patternRelay     { ParameterIDs::pattern };
    juce::WebSliderRelay axisRelay        { ParameterIDs::axis };
    juce::WebSliderRelay onDistRelay      { ParameterIDs::onDist };
    juce::WebSliderRelay offDistRelay     { ParameterIDs::offDist };
    juce::WebSliderRelay proximityEQRelay { ParameterIDs::proximityEQ };
    juce::WebSliderRelay padRelay         { ParameterIDs::pad };
    juce::WebSliderRelay outputGainRelay  { ParameterIDs::outputGain };
    juce::WebSliderRelay mixRelay         { ParameterIDs::mix };
    juce::WebSliderRelay oacPatternRelay  { ParameterIDs::oacPattern };
    juce::WebSliderRelay colourRelay      { ParameterIDs::colour };

    juce::WebToggleButtonRelay phaseInvertRelay { ParameterIDs::phaseInvert };
    juce::WebToggleButtonRelay oacEnableRelay   { ParameterIDs::oacEnable };
    juce::WebToggleButtonRelay oacAutoRelay     { ParameterIDs::oacAuto };
    juce::WebToggleButtonRelay oacReverseRelay  { ParameterIDs::oacReverse };

    juce::WebComboBoxRelay micModelRelay  { ParameterIDs::micModel };
    juce::WebComboBoxRelay lowCutRelay    { ParameterIDs::lowCut };

    // 2. WEBVIEW SECOND (depends on relays, destroyed middle)
    std::unique_ptr<juce::WebBrowserComponent> webView;

    // 3. PARAMETER ATTACHMENTS LAST (depend on relays + parameters, destroyed first)
    std::unique_ptr<juce::WebSliderParameterAttachment> patternAttachment;
    std::unique_ptr<juce::WebSliderParameterAttachment> axisAttachment;
    std::unique_ptr<juce::WebSliderParameterAttachment> onDistAttachment;
    std::unique_ptr<juce::WebSliderParameterAttachment> offDistAttachment;
    std::unique_ptr<juce::WebSliderParameterAttachment> proximityEQAttachment;
    std::unique_ptr<juce::WebSliderParameterAttachment> padAttachment;
    std::unique_ptr<juce::WebSliderParameterAttachment> outputGainAttachment;
    std::unique_ptr<juce::WebSliderParameterAttachment> mixAttachment;
    std::unique_ptr<juce::WebSliderParameterAttachment> oacPatternAttachment;
    std::unique_ptr<juce::WebSliderParameterAttachment> colourAttachment;

    std::unique_ptr<juce::WebToggleButtonParameterAttachment> phaseInvertAttachment;
    std::unique_ptr<juce::WebToggleButtonParameterAttachment> oacEnableAttachment;
    std::unique_ptr<juce::WebToggleButtonParameterAttachment> oacAutoAttachment;
    std::unique_ptr<juce::WebToggleButtonParameterAttachment> oacReverseAttachment;

    std::unique_ptr<juce::WebComboBoxParameterAttachment> micModelAttachment;
    std::unique_ptr<juce::WebComboBoxParameterAttachment> lowCutAttachment;

    // Resource provider
    juce::WebBrowserComponent::Resource makeResource (const char* data, int size, const juce::String& mime);
    std::optional<juce::WebBrowserComponent::Resource> getResource (const juce::String& url);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MicVaultAudioProcessorEditor)
};
