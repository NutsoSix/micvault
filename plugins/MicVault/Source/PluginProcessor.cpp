#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MicVaultAudioProcessor::MicVaultAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createParameterLayout())
{
    pMicModel    = apvts.getRawParameterValue (ParameterIDs::micModel);
    pPattern     = apvts.getRawParameterValue (ParameterIDs::pattern);
    pAxis        = apvts.getRawParameterValue (ParameterIDs::axis);
    pOnDist      = apvts.getRawParameterValue (ParameterIDs::onDist);
    pOffDist     = apvts.getRawParameterValue (ParameterIDs::offDist);
    pProximityEQ = apvts.getRawParameterValue (ParameterIDs::proximityEQ);
    pLowCut      = apvts.getRawParameterValue (ParameterIDs::lowCut);
    pPad         = apvts.getRawParameterValue (ParameterIDs::pad);
    pOutputGain  = apvts.getRawParameterValue (ParameterIDs::outputGain);
    pMix         = apvts.getRawParameterValue (ParameterIDs::mix);
    pPhaseInvert = apvts.getRawParameterValue (ParameterIDs::phaseInvert);
    pOacEnable   = apvts.getRawParameterValue (ParameterIDs::oacEnable);
    pOacAuto     = apvts.getRawParameterValue (ParameterIDs::oacAuto);
    pOacReverse  = apvts.getRawParameterValue (ParameterIDs::oacReverse);
    pOacPattern  = apvts.getRawParameterValue (ParameterIDs::oacPattern);
    pColour      = apvts.getRawParameterValue (ParameterIDs::colour);
}

juce::AudioProcessorValueTreeState::ParameterLayout MicVaultAudioProcessor::createParameterLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout layout;

    juce::StringArray modelChoices;
    for (const auto& m : Catalog::models)
        modelChoices.add (juce::String (m.code) + " " + m.name);

    layout.add (std::make_unique<AudioParameterChoice> (
        juce::ParameterID (ParameterIDs::micModel, 1), "Mic Model", modelChoices, 0));

    layout.add (std::make_unique<AudioParameterFloat> (
        juce::ParameterID (ParameterIDs::pattern, 1), "Polar Pattern",
        NormalisableRange<float> (0.0f, 1.0f), 0.5f));

    layout.add (std::make_unique<AudioParameterFloat> (
        juce::ParameterID (ParameterIDs::axis, 1), "Axis Rotation",
        NormalisableRange<float> (0.0f, 180.0f), 0.0f, "deg"));

    layout.add (std::make_unique<AudioParameterFloat> (
        juce::ParameterID (ParameterIDs::onDist, 1), "On-Axis Distance",
        NormalisableRange<float> (0.1f, 5.0f), 0.2f, "m"));

    layout.add (std::make_unique<AudioParameterFloat> (
        juce::ParameterID (ParameterIDs::offDist, 1), "Off-Axis Distance",
        NormalisableRange<float> (0.1f, 10.0f), 1.0f, "m"));

    layout.add (std::make_unique<AudioParameterFloat> (
        juce::ParameterID (ParameterIDs::proximityEQ, 1), "Proximity EQ",
        NormalisableRange<float> (0.0f, 1.0f), 0.5f));

    layout.add (std::make_unique<AudioParameterChoice> (
        juce::ParameterID (ParameterIDs::lowCut, 1), "Low Cut",
        juce::StringArray { "OFF", "1", "2", "3" }, 0));

    layout.add (std::make_unique<AudioParameterFloat> (
        juce::ParameterID (ParameterIDs::pad, 1), "Pad",
        NormalisableRange<float> (-12.0f, 0.0f), 0.0f, "dB"));

    layout.add (std::make_unique<AudioParameterFloat> (
        juce::ParameterID (ParameterIDs::outputGain, 1), "Output Gain",
        NormalisableRange<float> (-24.0f, 24.0f), 0.0f, "dB"));

    layout.add (std::make_unique<AudioParameterFloat> (
        juce::ParameterID (ParameterIDs::mix, 1), "Mix",
        NormalisableRange<float> (0.0f, 1.0f), 1.0f));

    layout.add (std::make_unique<AudioParameterBool> (
        juce::ParameterID (ParameterIDs::phaseInvert, 1), "Phase Invert", false));

    layout.add (std::make_unique<AudioParameterBool> (
        juce::ParameterID (ParameterIDs::oacEnable, 1), "Off-Axis Correction In", false));

    layout.add (std::make_unique<AudioParameterBool> (
        juce::ParameterID (ParameterIDs::oacAuto, 1), "Off-Axis Correction Auto", false));

    layout.add (std::make_unique<AudioParameterBool> (
        juce::ParameterID (ParameterIDs::oacReverse, 1), "Off-Axis Correction Reverse", false));

    layout.add (std::make_unique<AudioParameterFloat> (
        juce::ParameterID (ParameterIDs::oacPattern, 1), "Correction Pattern",
        NormalisableRange<float> (0.0f, 1.0f), 0.5f));

    // 2.0: the mic's tube / transformer. Sessions from 1.0 load with 0.
    layout.add (std::make_unique<AudioParameterFloat> (
        juce::ParameterID (ParameterIDs::colour, 2), "Color",
        NormalisableRange<float> (0.0f, 1.0f), 0.5f));

    return layout;
}

//==============================================================================
void MicVaultAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    dryBuffer.setSize (2, samplesPerBlock);
    scratch.setSize (4, samplesPerBlock);

    patternSm.reset (sampleRate, 0.030);
    axisSm.reset (sampleRate, 0.050);
    onDistSm.reset (sampleRate, 0.050);
    offDistSm.reset (sampleRate, 0.050);
    proxEQSm.reset (sampleRate, 0.030);
    padSm.reset (sampleRate, 0.030);
    outGainSm.reset (sampleRate, 0.030);
    mixSm.reset (sampleRate, 0.020);
    oacPatternSm.reset (sampleRate, 0.030);
    colourSm.reset (sampleRate, 0.030);
    colourSm.setCurrentAndTargetValue (pColour->load());

    patternSm.setCurrentAndTargetValue (pPattern->load());
    axisSm.setCurrentAndTargetValue (pAxis->load());
    onDistSm.setCurrentAndTargetValue (pOnDist->load());
    offDistSm.setCurrentAndTargetValue (pOffDist->load());
    proxEQSm.setCurrentAndTargetValue (pProximityEQ->load());
    padSm.setCurrentAndTargetValue (pPad->load());
    outGainSm.setCurrentAndTargetValue (pOutputGain->load());
    mixSm.setCurrentAndTargetValue (pMix->load());
    oacPatternSm.setCurrentAndTargetValue (pOacPattern->load());

    fadeTotal = juce::roundToInt (0.005 * sampleRate);
    fadeCount = 0;
    fadeDir = 0;
    activeModel = (int) pMicModel->load();
    pendingModel = activeModel;

    for (auto& c : chains)
    {
        c.reset();
        c.circuit.prepare (sampleRate);
    }

    applied = Applied {};
    applied.sampleRate = sampleRate;
    updateCoefficients (activeModel, sampleRate);
}

void MicVaultAudioProcessor::ChannelChain::reset() noexcept
{
    voicingLow.reset(); voicingHigh.reset(); presence.reset(); mid.reset();
    proximity.reset(); angleColor.reset(); padTone.reset();
    for (auto& b : correction) b.reset();
    cut1.reset(); cut2.reset();
    bodyLow.reset(); airLimit.reset();
    anglePolarity = 1.0f;
}

float MicVaultAudioProcessor::ChannelChain::processSample (float x, int circuitKind, float circuitAmount) noexcept
{
    x = voicingLow.processSample (x);
    x = voicingHigh.processSample (x);
    x = presence.processSample (x);
    x = mid.processSample (x);
    x = proximity.processSample (x);
    x = angleColor.processSample (x) * anglePolarity;
    for (auto& b : correction)
        x = b.processSample (x);
    x = bodyLow.processSample (x);
    x = airLimit.processSample (x);
    x = padTone.processSample (x);
    if (circuitKind != 0)
        x = circuit.process (x, circuitKind, circuitAmount);
    x = cut1.processSample (x);
    x = cut2.processSample (x);
    return x;
}

//==============================================================================
void MicVaultAudioProcessor::updateCoefficients (int modelIndex, double sampleRate)
{
    using Catalog::models;

    const auto& m = Catalog::model (modelIndex);

    // --- on-axis voicing ---
    if (m.bypassVoicing)
    {
        for (auto& c : chains)
        {
            c.voicingLow.setIdentity();
            c.voicingHigh.setIdentity();
            c.presence.setIdentity();
            c.mid.setIdentity();
        }
    }
    else
    {
        for (auto& c : chains)
        {
            c.voicingLow.setLowShelf  (sampleRate, m.tiltLowFreq,  m.tiltLowDb);
            c.voicingHigh.setHighShelf (sampleRate, m.tiltHighFreq, m.tiltHighDb);
            c.presence.setPeaking (sampleRate, m.presenceFreq, m.presenceDb, m.presenceQ);
            c.mid.setPeaking (sampleRate, m.midFreq, m.midDb, m.midQ);
        }
    }

    // --- capsule limits (2.0 mics) ---
    for (auto& c : chains)
    {
        if (m.bodyLow > 0.0f) c.bodyLow.setHighPass (sampleRate, m.bodyLow);
        else                  c.bodyLow.setIdentity();
        if (m.airLimit > 0.0f) c.airLimit.setLowPass (sampleRate, m.airLimit);
        else                   c.airLimit.setIdentity();
    }

    // --- proximity ---
    {
        const float w      = patternSm.getCurrentValue();
        const float wScale = w / 0.5f;                       // cardioid = 1, fig-8 = 2, omni = 0
        const float distFactor = juce::jlimit (0.0f, 1.0f,
            1.0f - std::log (onDistSm.getCurrentValue() / 0.1f) / std::log (50.0f));
        const float proxEQ = proxEQSm.getCurrentValue();
        const float proxDb = m.proxCloseDb * wScale * distFactor * (0.25f + 0.75f * proxEQ);

        for (auto& c : chains)
        {
            if (proxDb > -0.01f && proxDb < 0.01f) c.proximity.setIdentity();
            else c.proximity.setLowShelf (sampleRate, m.proxFreq, (double) proxDb);
        }
    }

    // --- polar/angle coloration ---
    const float thetaDeg = axisSm.getCurrentValue();
    const float theta    = juce::degreesToRadians (thetaDeg);
    const float wNative  = patternSm.getCurrentValue();
    const bool  reversed = pOacReverse->load() > 0.5f;
    const float wEff     = reversed ? -wNative : wNative; // REV rotates the pattern 180°
    const float response  = (1.0f - wNative) + wEff * std::cos (theta);
    const float offAmount = juce::jlimit (0.0f, 1.0f, std::sin (theta)) * std::abs (wEff);

    for (auto& c : chains)
    {
        c.anglePolarity = response < 0.0f ? -1.0f : 1.0f;
        if (m.bypassVoicing || offAmount < 0.005f) c.angleColor.setIdentity();
        else c.angleColor.setLowShelf (sampleRate, m.rearFreq, m.rearDb * offAmount);
    }

    // --- pad tone shift (pad changes tone on select models, like the originals) ---
    const float padNow = padSm.getCurrentValue();
    for (auto& c : chains)
    {
        if (m.padTone && padNow < -0.1f)
            c.padTone.setLowShelf (sampleRate, m.padToneFreq,
                                   m.padToneDb * (padNow / -12.0f));
        else
            c.padTone.setIdentity();
    }

    // --- off-axis correction bank ---
    const bool  oacOn    = pOacEnable->load() > 0.5f;
    const bool  oacAuto  = pOacAuto->load() > 0.5f;
    float wTargetRaw = oacOn ? oacPatternSm.getCurrentValue() : wNative;
    if (reversed) wTargetRaw = -wTargetRaw;
    const float wTarget  = wTargetRaw;
    const float depth   = juce::jlimit (0.0f, 1.0f,
        0.35f + 0.65f * std::log (offDistSm.getCurrentValue() / 0.1f) / std::log (100.0f));

    for (auto& c : chains)
    {
        for (int i = 0; i < kNumBands; ++i)
        {
            if (! oacOn)
            {
                c.correction[(size_t) i].setIdentity();
                continue;
            }

            const double fc   = kBandCenterHz[(size_t) i];
            const double shape = 1.0 / (1.0 + std::pow (fc / (double) m.rearFreq, 2.0));
            float g = (float) (m.rearDb * shape * depth * (wTarget - wEff));

            if (oacAuto && fc < 1000.0)
                g = 0.0f; // AUTO disables correction below ~1 kHz

            if (std::abs (g) < 0.01f) c.correction[(size_t) i].setIdentity();
            else c.correction[(size_t) i].setPeaking (sampleRate, fc, (double) g, 2.2);
        }
    }

    // --- low-cut stages ---
    const int cutStages = (int) std::round (pLowCut->load());

    // A mic whose original has no low cut gets the studio's: 80, 50 and 30 Hz.
    const bool ownCut = m.cut1 > 0.0f || modelIndex < 36;
    const float f1 = ownCut ? m.cut1 : 80.0f, f2 = ownCut ? m.cut2 : 50.0f, f3 = ownCut ? m.cut3 : 30.0f;
    for (auto& c : chains)
    {
        c.cut1.setIdentity(); c.cut2.setIdentity();
        if (cutStages >= 1 && f1 > 0.0f) c.cut1.setHighPass (sampleRate, f1);
        if (cutStages >= 2 && f2 > 0.0f) c.cut2.setHighPass (sampleRate, f2);
        // Stage 3 uses cut2 cascaded with cut1 (steeper); cut3 models the
        // steepest slope on models that define three corner frequencies.
        if (cutStages >= 3 && f3 > 0.0f) c.cut2.setHighPass (sampleRate, f3);
    }

    applied.model      = modelIndex;
    applied.pattern    = wNative;
    applied.theta      = thetaDeg;
    applied.proxEQ     = proxEQSm.getCurrentValue();
    applied.onDist     = onDistSm.getCurrentValue();
    applied.offDist    = offDistSm.getCurrentValue();
    applied.lowCut     = cutStages;
    applied.oacPattern = oacPatternSm.getCurrentValue();
    applied.oacEnable  = oacOn;
    applied.oacAuto    = oacAuto;
    applied.oacReverse = pOacReverse->load() > 0.5f;
    applied.padDb      = padNow;
    applied.sampleRate = sampleRate;
}

//==============================================================================
void MicVaultAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    if (numSamples <= 0)
        return;

    // --- model switch (click-protected crossfade) ---
    const int requestedModel = (int) pMicModel->load();
    if (requestedModel != pendingModel && fadeDir == 0)
    {
        pendingModel = requestedModel;
        fadeDir = -1;
        fadeCount = fadeTotal;
    }

    // --- update smoothed targets ---
    patternSm.setTargetValue (pPattern->load());
    axisSm.setTargetValue (pAxis->load());
    onDistSm.setTargetValue (pOnDist->load());
    offDistSm.setTargetValue (pOffDist->load());
    proxEQSm.setTargetValue (pProximityEQ->load());
    padSm.setTargetValue (pPad->load());
    outGainSm.setTargetValue (pOutputGain->load());
    mixSm.setTargetValue (pMix->load());
    oacPatternSm.setTargetValue (pOacPattern->load());
    colourSm.setTargetValue (pColour->load());

    // The filters are recomputed once per block: move these on by one block.
    // (1.0 never did, so PATTERN, AXIS, the distances, PROX EQ, the PAD and the
    // correction pattern stayed where they were when the plugin was started.)
    const float padFrom = padSm.getCurrentValue();
    for (auto* sm : { &patternSm, &axisSm, &onDistSm, &offDistSm, &proxEQSm, &padSm, &oacPatternSm })
        sm->skip (numSamples);

    // --- recompute coefficients when inputs have moved ---
    const bool modelSwitched = fadeDir == -1 && pendingModel != applied.model;
    if (applied.sampleRate != getSampleRate()
        || modelSwitched
        || applied.model < 0
        || std::abs (patternSm.getCurrentValue() - applied.pattern) > 1.0e-5f
        || std::abs (axisSm.getCurrentValue() - applied.theta) > 1.0e-5f
        || std::abs (proxEQSm.getCurrentValue() - applied.proxEQ) > 1.0e-5f
        || std::abs (onDistSm.getCurrentValue() - applied.onDist) > 1.0e-5f
        || std::abs (offDistSm.getCurrentValue() - applied.offDist) > 1.0e-5f
        || std::abs (oacPatternSm.getCurrentValue() - applied.oacPattern) > 1.0e-5f
        || std::abs (padSm.getCurrentValue() - applied.padDb) > 1.0e-5f
        || (pOacEnable->load() > 0.5f) != applied.oacEnable
        || (pOacAuto->load() > 0.5f) != applied.oacAuto
        || (pOacReverse->load() > 0.5f) != applied.oacReverse
        || ((int) std::round (pLowCut->load())) != applied.lowCut)
    {
        updateCoefficients (applied.model < 0 ? activeModel : applied.model, getSampleRate());
        applied.sampleRate = getSampleRate();
    }

    // --- per-sample scalar envelopes (computed once, shared by both channels) ---
    auto* outGainScr = scratch.getWritePointer (0);
    auto* mixScr     = scratch.getWritePointer (1);
    auto* envScr     = scratch.getWritePointer (2);
    auto* colScr     = scratch.getWritePointer (3);

    const float padTo = padSm.getCurrentValue();
    const bool  phaseFlip = pPhaseInvert->load() > 0.5f;
    const float phaseMul = phaseFlip ? -1.0f : 1.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        outGainScr[i] = juce::Decibels::decibelsToGain (outGainSm.getNextValue() + padFrom + (padTo - padFrom) * (float) (i + 1) / (float) numSamples) * phaseMul;
        mixScr[i]     = mixSm.getNextValue();
        colScr[i]     = colourSm.getNextValue();

        // crossfade envelope for model switches (1.0 when idle)
        if (fadeDir < 0)
        {
            fadeCount -= 1;
            if (fadeCount <= 0)
            {
                activeModel = pendingModel;
                applied.model = -1; // force recompute for the new model
                updateCoefficients (activeModel, getSampleRate());
                applied.sampleRate = getSampleRate();
                fadeDir = 1;
                fadeCount = 0;
            }
        }
        else if (fadeDir > 0)
        {
            fadeCount += 1;
            if (fadeCount >= fadeTotal)
                fadeDir = 0;
        }

        envScr[i] = (fadeDir == 0) ? 1.0f : (float) fadeCount / (float) juce::jmax (1, fadeTotal);
    }

    // --- dry copy ---
    const int numChannels = juce::jmin (2, buffer.getNumChannels());
    dryBuffer.copyFrom (0, 0, buffer.getReadPointer (0), numSamples);
    if (numChannels > 1)
        dryBuffer.copyFrom (1, 0, buffer.getReadPointer (1), numSamples);

    const int   kind  = Catalog::model (activeModel).circuit;
    const float depth = Catalog::model (activeModel).colour;

    // --- process ---
    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* src = buffer.getWritePointer (ch);
        auto& chain = chains[(size_t) ch];
        const auto* dry = dryBuffer.getReadPointer (ch);

        for (int i = 0; i < numSamples; ++i)
        {
            const float wet = chain.processSample (src[i], kind, colScr[i] * depth) * outGainScr[i];
            const float mx  = mixScr[i];
            src[i] = (dry[i] * (1.0f - mx) + wet * mx) * envScr[i];
        }
    }

    // --- metering ---
    for (int ch = 0; ch < numChannels; ++ch)
        meterLevel[(size_t) ch].store (buffer.getMagnitude (ch, 0, numSamples),
                                       std::memory_order_relaxed);
}

//==============================================================================
void MicVaultAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MicVaultAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
    {
        // a session from 1.0 has no COLOR: load it without
        if (xmlState->getChildByAttribute ("id", ParameterIDs::colour) == nullptr)
        {
            auto* e = xmlState->createNewChildElement ("PARAM");
            e->setAttribute ("id", ParameterIDs::colour);
            e->setAttribute ("value", 0.0);
        }
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
    }
}

juce::AudioProcessorEditor* MicVaultAudioProcessor::createEditor()
{
    return new MicVaultAudioProcessorEditor (*this);
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MicVaultAudioProcessor();
}
