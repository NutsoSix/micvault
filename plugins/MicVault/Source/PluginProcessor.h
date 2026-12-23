#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_data_structures/juce_data_structures.h>

#include <atomic>
#include <array>

#include "ParameterIDs.hpp"
#include "DspUtils.h"
#include "CatalogData.h"

class MicVaultAudioProcessor : public juce::AudioProcessor
{
public:
    MicVaultAudioProcessor();
    ~MicVaultAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Editor-facing state (public: the editor and native functions read these)
    juce::AudioProcessorValueTreeState apvts;
    std::atomic<float> meterLevel[2] { { 0.0f }, { 0.0f } };

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    static constexpr int kNumBands = 12;
    static constexpr double kBandCenterHz[kNumBands] = {
        60.0, 95.0, 150.0, 238.0, 378.0, 600.0,
        952.0, 1511.0, 2399.0, 3807.0, 6044.0, 9592.0
    };

    struct ChannelChain
    {
        mv::Biquad voicingLow, voicingHigh, presence, mid;
        mv::Biquad proximity;
        mv::Biquad angleColor;
        mv::Biquad padTone;
        std::array<mv::Biquad, kNumBands> correction;
        mv::Biquad cut1, cut2;
        mv::Biquad bodyLow, airLimit;   // 2.0 mics: where the capsule stops
        mv::Circuit circuit;
        float anglePolarity = 1.0f;

        void reset() noexcept;
        float processSample (float x, int circuitKind, float circuitAmount) noexcept;
    };

    // Raw parameter atomics (cached in constructor)
    std::atomic<float>* pMicModel    = nullptr;
    std::atomic<float>* pPattern     = nullptr;
    std::atomic<float>* pAxis        = nullptr;
    std::atomic<float>* pOnDist      = nullptr;
    std::atomic<float>* pOffDist     = nullptr;
    std::atomic<float>* pProximityEQ = nullptr;
    std::atomic<float>* pLowCut      = nullptr;
    std::atomic<float>* pPad         = nullptr;
    std::atomic<float>* pOutputGain  = nullptr;
    std::atomic<float>* pMix         = nullptr;
    std::atomic<float>* pPhaseInvert = nullptr;
    std::atomic<float>* pOacEnable   = nullptr;
    std::atomic<float>* pOacAuto     = nullptr;
    std::atomic<float>* pOacReverse  = nullptr;
    std::atomic<float>* pOacPattern  = nullptr;
    std::atomic<float>* pColour      = nullptr;

    // Smoothed parameters
    juce::SmoothedValue<float> patternSm, axisSm, onDistSm, offDistSm, proxEQSm,
                               padSm, outGainSm, mixSm, oacPatternSm, colourSm;

    // Coefficient bookkeeping — recompute only when inputs move
    struct Applied
    {
        int   model = -1;
        float pattern = -1.0f, theta = -1.0f, proxEQ = -1.0f;
        float onDist = -1.0f, offDist = -1.0f;
        int   lowCut = -1;
        float oacPattern = -1.0f;
        float padDb = -999.0f;
        bool  oacEnable = false, oacAuto = false, oacReverse = false;
        double sampleRate = 0.0;
    } applied;

    void updateCoefficients (int modelIndex, double sampleRate);

    std::array<ChannelChain, 2> chains;
    juce::AudioBuffer<float> dryBuffer;
    juce::AudioBuffer<float> scratch;   // 4 rows: out-gain linear, mix, fade env, colour

    // Model-switch crossfade (click protection)
    int  activeModel = 0;
    int  fadeCount = 0;
    int  fadeTotal = 0;
    int  fadeDir = 0; // -1 fading out, +1 fading in, 0 idle
    int  pendingModel = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MicVaultAudioProcessor)
};
