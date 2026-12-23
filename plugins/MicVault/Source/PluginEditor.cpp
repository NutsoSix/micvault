#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "ParameterIDs.hpp"
#include "BinaryData.h"

#if JUCE_WINDOWS
 #include <windows.h>
#endif

//==============================================================================
#if JUCE_WINDOWS
namespace
{
// A dedicated WebView2 profile per process.  Using the bare temp directory (or
// the WebView2 default) collides with other WebView2 apps - Ableton Live, for
// example, keeps its profile in %TEMP%\EBWebView - and the second app to start
// gets a blank white view.  Profiles from old sessions are pruned after 3 days.
juce::File getWebView2UserDataFolder()
{
    auto base = juce::File::getSpecialLocation (juce::File::tempDirectory)
                    .getChildFile ("Nfld-MicVault-WebView2");

    if (base.isDirectory())
    {
        const auto cutoff = juce::Time::getCurrentTime() - juce::RelativeTime::days (3.0);

        for (const auto& entry : juce::RangedDirectoryIterator (base, false, "*",
                                                                juce::File::findDirectories))
            if (entry.getFile().getLastModificationTime() < cutoff)
                entry.getFile().deleteRecursively();
    }

    auto dir = base.getChildFile (juce::String ((juce::int64) ::GetCurrentProcessId()));
    dir.createDirectory();
    return dir;
}
}
#endif

//==============================================================================
MicVaultAudioProcessorEditor::MicVaultAudioProcessorEditor (MicVaultAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Plate size from Design/v1-ui-map.json: 62.5 Ã— 38.75 cells @ 16 px
    setSize (kPlateW, kPlateH);

    webView = std::make_unique<juce::WebBrowserComponent>(
        juce::WebBrowserComponent::Options()
            .withBackend(juce::WebBrowserComponent::Options::Backend::webview2)
            .withWinWebView2Options(
                juce::WebBrowserComponent::Options::WinWebView2{}
                    .withUserDataFolder (getWebView2UserDataFolder())
                    .withBackgroundColour (juce::Colour (0xff101014))) // match plate â€” kills drag-flash
            .withNativeIntegrationEnabled()
            .withOptionsFrom(patternRelay)
            .withOptionsFrom(axisRelay)
            .withOptionsFrom(onDistRelay)
            .withOptionsFrom(offDistRelay)
            .withOptionsFrom(proximityEQRelay)
            .withOptionsFrom(padRelay)
            .withOptionsFrom(outputGainRelay)
            .withOptionsFrom(mixRelay)
            .withOptionsFrom(oacPatternRelay)
            .withOptionsFrom(colourRelay)
            .withOptionsFrom(phaseInvertRelay)
            .withOptionsFrom(oacEnableRelay)
            .withOptionsFrom(oacAutoRelay)
            .withOptionsFrom(oacReverseRelay)
            .withOptionsFrom(micModelRelay)
            .withOptionsFrom(lowCutRelay)
            .withResourceProvider([this](const auto& url) {
                return getResource(url);
            })
            // Preset UI scales (settings chips): resize the window, aspect locked
            .withNativeFunction ("setUiScale",
                [this] (const juce::Array<juce::var>& args, juce::WebBrowserComponent::NativeFunctionCompletion complete)
                {
                    if (args.size() > 0)
                        setUiScaleAndSize ((double) args[0]);
                    complete ({});
                })
            // In-page corner grip (apc-fit.js)
            .withNativeFunction ("resizeGripStart",
                [this] (const juce::Array<juce::var>&, juce::WebBrowserComponent::NativeFunctionCompletion complete)
                {
                    gripStartW = getWidth();
                    gripStartH = getHeight();
                    complete ({});
                })
            .withNativeFunction ("resizeGrip",
                [this] (const juce::Array<juce::var>& args, juce::WebBrowserComponent::NativeFunctionCompletion complete)
                {
                    if (args.size() >= 1 && gripStartW > 0)
                    {
                        const int lo = juce::roundToInt (kPlateW * kMinUiScale);
                        const int hi = juce::roundToInt (kPlateW * kMaxUiScale);
                        const int newW = juce::jlimit (lo, hi, gripStartW + (int) args[0]);
                        setSize (newW, juce::roundToInt (newW / kAspect));
                    }
                    complete ({});
                })
            .withNativeFunction ("resizeGripEnd",
                [this] (const juce::Array<juce::var>&, juce::WebBrowserComponent::NativeFunctionCompletion complete)
                {
                    gripStartW = gripStartH = 0;
                    complete ({});
                })
            .withNativeFunction ("getUiPrefs",
                [this] (const juce::Array<juce::var>&, juce::WebBrowserComponent::NativeFunctionCompletion complete)
                {
                    auto* prefs = new juce::DynamicObject();
                    prefs->setProperty ("uiScale",
                        (double) audioProcessor.apvts.state.getProperty ("uiScale", 1.0));
                    complete (juce::var (prefs));
                })
            // Meter levels for the output VU well: returns [leftDb, rightDb]
            .withNativeFunction ("getMeterLevel",
                [this] (const juce::Array<juce::var>&, juce::WebBrowserComponent::NativeFunctionCompletion complete)
                {
                    auto* arr = new juce::DynamicObject();
                    arr->setProperty ("l", (double) audioProcessor.meterLevel[0].load (std::memory_order_relaxed));
                    arr->setProperty ("r", (double) audioProcessor.meterLevel[1].load (std::memory_order_relaxed));
                    complete (juce::var (arr));
                })
    );

    addAndMakeVisible(*webView);

    // CRITICAL: Create parameter attachments AFTER WebBrowserComponent
    patternAttachment     = std::make_unique<juce::WebSliderParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::pattern),     patternRelay,     nullptr);
    axisAttachment        = std::make_unique<juce::WebSliderParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::axis),        axisRelay,        nullptr);
    onDistAttachment      = std::make_unique<juce::WebSliderParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::onDist),      onDistRelay,      nullptr);
    offDistAttachment     = std::make_unique<juce::WebSliderParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::offDist),     offDistRelay,     nullptr);
    proximityEQAttachment = std::make_unique<juce::WebSliderParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::proximityEQ), proximityEQRelay, nullptr);
    padAttachment         = std::make_unique<juce::WebSliderParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::pad),         padRelay,         nullptr);
    outputGainAttachment  = std::make_unique<juce::WebSliderParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::outputGain),  outputGainRelay,  nullptr);
    mixAttachment         = std::make_unique<juce::WebSliderParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::mix),         mixRelay,         nullptr);
    oacPatternAttachment  = std::make_unique<juce::WebSliderParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::oacPattern),  oacPatternRelay,  nullptr);
    colourAttachment      = std::make_unique<juce::WebSliderParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::colour),      colourRelay,      nullptr);

    phaseInvertAttachment = std::make_unique<juce::WebToggleButtonParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::phaseInvert), phaseInvertRelay, nullptr);
    oacEnableAttachment   = std::make_unique<juce::WebToggleButtonParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::oacEnable),   oacEnableRelay,   nullptr);
    oacAutoAttachment     = std::make_unique<juce::WebToggleButtonParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::oacAuto),     oacAutoRelay,     nullptr);
    oacReverseAttachment  = std::make_unique<juce::WebToggleButtonParameterAttachment>  (*audioProcessor.apvts.getParameter (ParameterIDs::oacReverse),  oacReverseRelay,  nullptr);

    micModelAttachment    = std::make_unique<juce::WebComboBoxParameterAttachment>(*audioProcessor.apvts.getParameter (ParameterIDs::micModel),    micModelRelay,    nullptr);
    lowCutAttachment      = std::make_unique<juce::WebComboBoxParameterAttachment>(*audioProcessor.apvts.getParameter (ParameterIDs::lowCut),      lowCutRelay,      nullptr);

    // Resizable window â€” corner drag via in-page grip + preset scales, aspect locked.
    setResizable (true, true);
    setResizeLimits (juce::roundToInt (kPlateW * kMinUiScale), juce::roundToInt (kPlateH * kMinUiScale),
                     juce::roundToInt (kPlateW * kMaxUiScale), juce::roundToInt (kPlateH * kMaxUiScale));
    if (auto* bc = getConstrainer())
        bc->setFixedAspectRatio (kAspect);

    // Restore persisted UI scale, then size the window.
    const double uiScale = juce::jlimit (kMinUiScale, kMaxUiScale,
        (double) audioProcessor.apvts.state.getProperty ("uiScale", 1.0));
    setSize (juce::roundToInt (kPlateW * uiScale), juce::roundToInt (kPlateH * uiScale));

    // CRITICAL: Load embedded web content (NOT data URI!)
    webView->goToURL(juce::WebBrowserComponent::getResourceProviderRoot());
}

void MicVaultAudioProcessorEditor::setUiScaleAndSize (double s)
{
    s = juce::jlimit (kMinUiScale, kMaxUiScale, s);
    audioProcessor.apvts.state.setProperty ("uiScale", s, nullptr);
    setSize (juce::roundToInt (kPlateW * s), juce::roundToInt (kPlateH * s));
}

void MicVaultAudioProcessorEditor::snapWindowToAspect()
{
    if (getWidth() <= 0 || getHeight() <= 0)
        return;

    const double current = (double) getWidth() / (double) getHeight();
    if (std::abs (current - kAspect) < 0.001)
        return;

    setSize (getWidth(), juce::roundToInt (getWidth() / kAspect));
}

MicVaultAudioProcessorEditor::~MicVaultAudioProcessorEditor()
{
}

//==============================================================================
void MicVaultAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
}

void MicVaultAudioProcessorEditor::resized()
{
    if (webView != nullptr)
        webView->setBounds (getLocalBounds());

    snapWindowToAspect();
}

//==============================================================================
// Resource Provider Implementation

juce::WebBrowserComponent::Resource
MicVaultAudioProcessorEditor::makeResource (const char* data, int size, const juce::String& mime)
{
    std::vector<std::byte> bytes ((size_t) size);
    if (size > 0)
        std::memcpy (bytes.data(), data, (size_t) size);

    return juce::WebBrowserComponent::Resource { std::move (bytes), mime };
}

std::optional<juce::WebBrowserComponent::Resource> MicVaultAudioProcessorEditor::getResource (const juce::String& url)
{
    auto path = url;

    if (const auto root = juce::WebBrowserComponent::getResourceProviderRoot(); path.startsWith (root))
        path = path.substring (root.length());

    if (const auto query = path.indexOfChar ('?'); query >= 0)
        path = path.substring (0, query);

    if (const auto hash = path.indexOfChar ('#'); hash >= 0)
        path = path.substring (0, hash);

    if (path.isEmpty() || path == "/" || path == "index.html")
    {
        int size = 0;
        if (auto* data = BinaryData::getNamedResource ("index_html", size))
            return makeResource (data, size, "text/html");
    }

    return std::nullopt;
}
