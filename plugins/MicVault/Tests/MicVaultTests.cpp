/* Every microphone and every control of MicVault, measured on the real
   processor. Exit code 1 when a mic is not usable or a control does nothing. */
#include "PluginProcessor.h"

#include <cmath>
#include <cstdio>
#include <memory>
#include <set>
#include <string>
#include <vector>

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();

namespace
{
constexpr double kRate = 48000.0;
constexpr int kBlock = 256;
int checks = 0, fails = 0;

void check (bool ok, const juce::String& what)
{
    ++checks;
    if (! ok) { ++fails; std::printf ("FAIL: %s\n", what.toRawUTF8()); }
}

struct Rig
{
    std::unique_ptr<juce::AudioProcessor> base { createPluginFilter() };
    MicVaultAudioProcessor& p { *dynamic_cast<MicVaultAudioProcessor*> (base.get()) };

    Rig() { p.setPlayConfigDetails (2, 2, kRate, kBlock); p.prepareToPlay (kRate, kBlock); }

    void set (const char* id, float v)
    {
        auto* q = p.apvts.getParameter (id);
        q->setValueNotifyingHost (q->convertTo0to1 (v));
    }

    // Plays a signal through after letting the knobs settle.
    std::vector<float> play (const std::vector<float>& in, int settle = 40)
    {
        juce::AudioBuffer<float> b (2, kBlock);
        juce::MidiBuffer m;
        for (int i = 0; i < settle; ++i) { b.clear(); p.processBlock (b, m); }
        std::vector<float> out;
        for (size_t at = 0; at < in.size(); at += (size_t) kBlock)
        {
            for (int i = 0; i < kBlock; ++i)
                for (int c = 0; c < 2; ++c) b.setSample (c, i, at + (size_t) i < in.size() ? in[at + (size_t) i] : 0.0f);
            p.processBlock (b, m);
            for (int i = 0; i < kBlock; ++i) out.push_back (b.getSample (0, i));
        }
        return out;
    }
};

const double kFreqs[] = { 40, 80, 160, 315, 630, 1250, 2500, 5000, 8000, 12000, 16000 };

std::vector<double> response (Rig& r)          // dB at kFreqs, small signal
{
    std::vector<float> imp (8192, 0.0f);
    imp[0] = 0.001f;
    const auto h = r.play (imp);
    std::vector<double> out;
    for (double f : kFreqs)
    {
        double re = 0.0, im = 0.0;
        for (size_t i = 0; i < h.size(); ++i)
        {
            const double a = juce::MathConstants<double>::twoPi * f * (double) i / kRate;
            re += h[i] * std::cos (a); im -= h[i] * std::sin (a);
        }
        out.push_back (20.0 * std::log10 (1.0e-9 + 1000.0 * std::sqrt (re * re + im * im)));
    }
    return out;
}

std::vector<float> sine (double f, double amp, int n = 24000)
{
    std::vector<float> s ((size_t) n);
    for (int i = 0; i < n; ++i) s[(size_t) i] = (float) (amp * std::sin (juce::MathConstants<double>::twoPi * f * i / kRate));
    return s;
}

double harmonicsPercent (const std::vector<float>& s, double f)
{
    auto level = [&] (double g)
    {
        double re = 0.0, im = 0.0;
        for (int i = 12000; i < 12000 + 46 * 256; ++i)   // 46 whole cycles of 187.5 Hz: no leakage
        {
            const double a = juce::MathConstants<double>::twoPi * g * i / kRate;
            re += s[(size_t) i] * std::cos (a); im += s[(size_t) i] * std::sin (a);
        }
        return std::sqrt (re * re + im * im);
    };
    return 100.0 * std::hypot (level (2 * f), level (3 * f)) / level (f);
}

double largest (const std::vector<double>& a, const std::vector<double>& b)
{
    double d = 0.0;
    for (size_t i = 0; i < a.size(); ++i) d = std::max (d, std::abs (a[i] - b[i]));
    return d;
}
} // namespace

int main()
{
    juce::ScopedJuceInitialiser_GUI gui;

    // ---- the catalog
    std::set<std::string> codes, names;
    int mics = 0;
    for (const auto& m : Catalog::models)
    {
        codes.insert (m.code); names.insert (m.name);
        if (! m.bypassVoicing) ++mics;
        check (std::string (m.blurb).size() > 20, juce::String (m.code) + " has a description");
    }
    check (mics == 128 && mics == Catalog::kNumMicrophones, "128 microphones");
    check ((int) codes.size() == Catalog::kNumModels && (int) names.size() == Catalog::kNumModels, "every code and name is there once");
    check (std::string (Catalog::model (0).code) == "LC-01" && std::string (Catalog::model (21).code) == "DM-02"
           && std::string (Catalog::model (28).code) == "RM-01" && Catalog::model (35).bypassVoicing, "1.0 sessions keep their microphone");
    check (std::string (Catalog::model (36).code) == "LC-19" && std::string (Catalog::model (64).code) == "RM-10", "2.0 sessions keep their microphone");
    check (std::string (Catalog::model (65).code) == "SV-01" && std::string (Catalog::model (97).code) == "SI-01"
           && std::string (Catalog::model (128).code) == "SI-32", "32 stage vocal and 32 stage instrument microphones");

    // ---- every mic: sane curve, sane harmonics, and no two alike
    std::vector<std::vector<double>> curves;
    {
        Rig r;
        r.set ("onDist", 1.0f);
        std::printf ("%-28s", "dB at");
        for (double f : kFreqs) std::printf ("%7.0f", f);
        std::printf ("   THD%% at -12 dB, COLOR 100\n");
        for (int i = 0; i < Catalog::kNumModels; ++i)
        {
            const auto& m = Catalog::model (i);
            r.set ("micModel", (float) i);
            r.set ("colour", 0.0f);
            auto c = response (r);
            r.set ("colour", 1.0f);
            const double thd = harmonicsPercent (r.play (sine (187.5, 0.25)), 187.5);
            std::printf ("%-6s %-21s", m.code, m.name);
            for (double v : c) std::printf ("%7.1f", v);
            std::printf ("   %.2f\n", thd);

            bool ok = true;
            for (double v : c) ok = ok && std::isfinite (v) && v < 12.0 && v > -30.0;
            check (ok, juce::String (m.code) + " has a usable curve");
            check (m.circuit == 0 ? thd < 0.01 : (thd > 0.05 && thd < 6.0), juce::String (m.code) + " harmonics " + juce::String (thd, 3) + " %");
            curves.push_back (std::move (c));
        }
        for (int a = 0; a < Catalog::kNumModels; ++a)
            for (int b = a + 1; b < Catalog::kNumModels; ++b)
            {
                if (Catalog::model (a).family == Catalog::sr && Catalog::model (b).family == Catalog::sr) continue;
                const double d = largest (curves[(size_t) a], curves[(size_t) b]);
                check (d > 0.5, juce::String (Catalog::model (a).code) + " and " + Catalog::model (b).code + " sound alike (" + juce::String (d, 2) + " dB)");
            }
    }

    // ---- REV turns a figure-8 around: same sound, opposite polarity on axis
    {
        Rig r;
        r.set ("colour", 0.0f);
        r.set ("pattern", 1.0f);
        const auto front = r.play (sine (187.5, 0.25));
        r.set ("oacReverse", 1.0f);
        const auto back = r.play (sine (187.5, 0.25));
        double dot = 0.0, e = 0.0;
        for (size_t i = 12000; i < 23776; ++i) { dot += front[i] * back[i]; e += front[i] * front[i]; }
        check (e > 0.0 && std::abs (dot / e + 1.0) < 0.02, "REV turns a figure-8 around (" + juce::String (dot / e, 3) + ")");
    }

    // ---- every control does something while the plugin runs
    {
        Rig r;
        r.set ("axis", 60.0f);
        r.set ("onDist", 0.3f);
        const auto ref = response (r);
        struct K { const char* id; float v, back; };
        for (const auto& k : { K { "pattern", 1.0f, 0.5f }, K { "axis", 0.0f, 60.0f }, K { "onDist", 5.0f, 0.3f }, K { "proximityEQ", 0.0f, 0.5f },
                               K { "lowCut", 1.0f, 0.0f }, K { "pad", -12.0f, 0.0f }, K { "outputGain", 6.0f, 0.0f } })
        {
            r.set (k.id, k.v);
            const double d = largest (ref, response (r));
            r.set (k.id, k.back);
            std::printf ("%-12s changes %.1f dB\n", k.id, d);
            check (d > 0.8, juce::String (k.id) + " does something");
            check (largest (ref, response (r)) < 0.02, juce::String (k.id) + " comes back");
        }
        r.set ("oacEnable", 1.0f); r.set ("oacPattern", 1.0f); r.set ("offDist", 10.0f);
        const auto corr = response (r);
        check (largest (ref, corr) > 0.8, "off-axis correction does something");
        r.set ("offDist", 0.1f);  check (largest (corr, response (r)) > 0.3, "offDist does something");
        r.set ("offDist", 10.0f); r.set ("oacPattern", 0.0f); check (largest (corr, response (r)) > 0.8, "oacPattern does something");
        r.set ("oacPattern", 1.0f); r.set ("oacAuto", 1.0f); check (largest (corr, response (r)) > 0.5, "oacAuto does something");
        r.set ("oacAuto", 0.0f); r.set ("oacReverse", 1.0f); check (largest (corr, response (r)) > 0.5, "oacReverse does something");
        r.set ("oacReverse", 0.0f); r.set ("oacEnable", 0.0f);

        // phase and mix
        const auto s = sine (1000.0, 0.1);
        r.set ("colour", 0.0f);
        const auto a = r.play (s);
        r.set ("phaseInvert", 1.0f);
        const auto b = r.play (s);
        double sum = 0.0; for (size_t i = 5000; i < 20000; ++i) sum = std::max (sum, (double) std::abs (a[i] + b[i]));
        check (sum < 1.0e-4, "phase inverts");
        r.set ("phaseInvert", 0.0f); r.set ("mix", 0.0f);
        const auto dry = r.play (s);
        double diff = 0.0; for (size_t i = 0; i < s.size(); ++i) diff = std::max (diff, (double) std::abs (dry[i] - s[i]));
        check (diff < 1.0e-6, "mix 0 % is the input");
    }

    // ---- low cut on every mic that is one
    {
        Rig r;
        for (int i = 36; i < Catalog::kNumModels; ++i)
        {
            r.set ("micModel", (float) i); r.set ("lowCut", 0.0f);
            const auto off = response (r);
            r.set ("lowCut", 1.0f);
            check (off[0] - response (r)[0] > 3.0, juce::String (Catalog::model (i).code) + " low cut works");
        }
    }

    // ---- knobs move without clicks, extremes stay finite
    {
        Rig r;
        r.set ("lowCut", 2.0f); r.set ("oacEnable", 1.0f);
        juce::AudioBuffer<float> b (2, kBlock);
        juce::MidiBuffer m;
        float last = 0.0f, still = 0.0f, moving = 0.0f;
        for (int n = 0; n < 400; ++n)
        {
            if (n > 200) { const float t = (float) (n % 100) / 100.0f; r.set ("pattern", t); r.set ("axis", 90.0f * t); r.set ("proximityEQ", t); r.set ("onDist", 0.1f + t); }
            for (int i = 0; i < kBlock; ++i)
                for (int c = 0; c < 2; ++c) b.setSample (c, i, (float) (0.3 * std::sin (juce::MathConstants<double>::twoPi * 200.0 * (n * kBlock + i) / kRate)));
            r.p.processBlock (b, m);
            for (int i = 0; i < kBlock; ++i)
            {
                const float v = b.getSample (0, i), d = std::abs (v - last);
                last = v;
                if (n > 40) (n <= 200 ? still : moving) = std::max (n <= 200 ? still : moving, d);
            }
        }
        std::printf ("largest step: still %.4f, knobs moving %.4f\n", still, moving);
        check (std::isfinite (moving) && moving < 4.0f * still, "knobs move without clicks");
    }

    // ---- sessions
    {
        Rig a, b;
        a.set ("micModel", 128.0f); a.set ("colour", 0.8f);
        juce::MemoryBlock mb;
        a.p.getStateInformation (mb);
        b.p.setStateInformation (mb.getData(), (int) mb.getSize());
        check (std::abs (b.p.apvts.getRawParameterValue ("colour")->load() - 0.8f) < 1.0e-3f
               && (int) b.p.apvts.getRawParameterValue ("micModel")->load() == 128, "a session comes back");

        std::unique_ptr<juce::XmlElement> x (juce::AudioProcessor::getXmlFromBinary (mb.getData(), (int) mb.getSize()));
        if (auto* e = x->getChildByAttribute ("id", "colour")) x->removeChildElement (e, true);
        if (auto* e = x->getChildByAttribute ("id", "micModel")) e->setAttribute ("value", 28.0);
        juce::AudioProcessor::copyXmlToBinary (*x, mb);
        b.p.setStateInformation (mb.getData(), (int) mb.getSize());
        check (b.p.apvts.getRawParameterValue ("colour")->load() == 0.0f
               && (int) b.p.apvts.getRawParameterValue ("micModel")->load() == 28, "a 1.0 session loads its mic, without COLOR");
    }

    std::printf ("\nMicVault tests: %d checks, %d failed\n", checks, fails);
    return fails == 0 ? 0 : 1;
}
