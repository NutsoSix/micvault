#pragma once

#include <array>
#include <cstddef>

// MicVault catalog — 64 studio microphones across five families, plus Direct.
// All voicing data is static; parsed into DSP coefficients at block rate.
// Source/ui/assemble.js reads the page's mic list from this table: one row per
// line pair, the description on its own line. Rows are only ever added at the
// end (sessions store the row number); the locker sorts them by code.

namespace Catalog
{

enum Family : int { lc = 0, sc = 1, dm = 2, rm = 3, sr = 4 };

static constexpr int kNumModels = 65;       // 64 microphones + SR-03 Reference Direct
static constexpr int kNumMicrophones = 64;
static constexpr int kNumFamilies = 5;

struct MicModelData
{
    const char* code;
    const char* name;
    int         family;
    // on-axis voicing (shelves + two bells)
    float tiltLowFreq, tiltLowDb;
    float tiltHighFreq, tiltHighDb;
    float presenceFreq, presenceDb, presenceQ;
    float midFreq, midDb, midQ;
    // proximity signature (low shelf at closest working distance)
    float proxFreq, proxCloseDb;
    // native polar character (gradient weight shaping)
    float wLowFreq, wLowScale;    // below wLowFreq the gradient weight relaxes toward wLowScale
    float wHighFreq, wHighScale;  // above wHighFreq it tends toward wHighScale
    // rear-lobe coloration (angle path shelf)
    float rearFreq, rearDb;
    // low-cut stages (Hz; 0 = stage unused)
    float cut1, cut2, cut3;
    // pad tone shift (pad also changes tone, like the physical originals)
    bool  padTone;
    float padToneFreq, padToneDb;
    // gain staging
    float normGainDb;
    bool  bypassVoicing;          // SR-03 Reference Direct (no microphone)
    // native pattern (for the UI radar ghost; 0=omni 1=fig-8)
    float nativeW;
    // 2.0: capsule / body limits (Hz; 0 = not used) and the electronics
    float bodyLow, airLimit;
    int   circuit;                // 0 clean, 1 tube, 2 transformer, 3 tube + transformer
    float colour;                 // how much of it at COLOR 100 % (0 ... 1)
    const char* blurb;
};

static constexpr float q2 = 0.7f, q1 = 1.0f, q3 = 1.5f;

inline constexpr std::array<MicModelData, kNumModels> models
{{
    // ---- LC — Large Diaphragm Condensers ----
    { "LC-01", "Gold Bottle",   Catalog::lc,  90.f,  2.5f, 8000.f, -1.5f, 10000.f, 2.0f, q2, 300.f, -1.5f, 0.6f, 110.f, 9.0f, 150.f, 0.20f, 4000.f, 0.75f, 500.f, -4.0f, 120.f, 70.f, 40.f, false, 300.f, 0.f,  2.0f, false, 0.5f, 0.f, 0.f, 3, 0.80f,
      "Legendary tube condenser with a large brass-style capsule — warm midrange, silky top. The first-call vocal mic." },
    { "LC-02", "Silver Bottle", Catalog::lc, 100.f,  2.0f, 10000.f, -2.5f,  9000.f, 1.5f, q2, 250.f, -1.0f, 0.6f, 110.f, 8.5f, 150.f, 0.20f, 4000.f, 0.70f, 600.f, -3.0f, 120.f, 70.f, 40.f, false, 300.f, 0.f,  2.0f, false, 0.5f, 0.f, 0.f, 3, 0.60f,
      "Same capsule family, tapered headbasket voicing — smoother and less colored than the Gold Bottle." },
    { "LC-03", "Vienna '65",    Catalog::lc, 120.f,  3.0f, 7000.f, -3.0f,  6500.f, 1.0f, q2, 400.f, -2.0f, 0.6f, 100.f, 8.0f, 150.f, 0.20f, 4000.f, 0.70f, 500.f, -5.0f,  80.f, 50.f, 30.f, true, 300.f, -1.5f, 1.0f, false, 0.5f, 0.f, 0.f, 3, 0.70f,
      "Mid-60s European tube design, warmer and darker voicing. Filter and pad fully modeled — the pad shifts tone." },
    { "LC-04", "Vienna NOS",    Catalog::lc, 120.f,  2.5f, 9000.f, -1.0f, 11000.f, 3.0f, q2, 500.f, -1.0f, 0.6f, 100.f, 8.0f, 150.f, 0.20f, 4000.f, 0.70f, 700.f, -3.0f,  80.f, 50.f, 30.f, true, 300.f, -1.0f, 1.5f, false, 0.5f, 0.f, 0.f, 3, 0.60f,
      "New-old-stock reissue of the Vienna — brighter and more modern than the original." },
    { "LC-05", "Estates Vintage", Catalog::lc, 100.f, 1.5f, 10000.f, 1.0f,  9000.f, 2.5f, q3, 700.f,  1.0f, 0.7f, 120.f, 8.0f, 150.f, 0.20f, 4000.f, 0.70f, 600.f, -4.0f, 150.f, 80.f, 40.f, true, 200.f, -2.0f, 2.0f, false, 0.5f, 0.f, 0.f, 2, 0.50f,
      "1970s split-backplate workhorse. Slightly softer than its modern descendant; pad changes tone." },
    { "LC-06", "Estates Modern", Catalog::lc, 100.f, 1.0f, 12000.f, 1.5f, 10000.f, 3.0f, q2, 800.f,  0.5f, 0.7f, 120.f, 8.0f, 150.f, 0.20f, 4000.f, 0.70f, 700.f, -3.5f, 150.f, 80.f, 40.f, true, 250.f, -1.5f, 2.0f, false, 0.5f, 0.f, 0.f, 2, 0.35f,
      "Current-production standard for broadcast and voice-over — brighter, lower noise." },
    { "LC-07", "Estates Extended", Catalog::lc, 40.f, 2.0f, 14000.f, 1.0f,  9000.f, 2.0f, q2, 11500.f, -1.5f, 2.0f, 120.f, 8.5f, 150.f, 0.20f, 4000.f, 0.70f, 700.f, -3.0f, 150.f, 80.f, 40.f, false, 250.f, 0.f,  2.5f, false, 0.5f, 0.f, 0.f, 2, 0.40f,
      "Boutique modification of the Estates — extended low and high ends without extra sibilance." },
    { "LC-08", "Copenhagen",    Catalog::lc, 100.f, 1.0f,  6000.f, 1.5f, 10000.f, 4.0f, 0.5f, 600.f,  1.0f, 0.7f, 120.f, 7.5f, 150.f, 0.25f, 4000.f, 0.70f, 700.f, -3.5f, 150.f, 80.f, 40.f, false, 250.f, 0.f,  2.0f, false, 0.5f, 0.f, 0.f, 1, 0.40f,
      "Danish modern classic with a wide presence lift in the 3-12 kHz region." },
    { "LC-09", "Sheen '53",     Catalog::lc, 120.f,  1.0f, 12000.f, 3.0f, 10000.f, 3.5f, 0.6f, 350.f, -1.0f, 0.6f, 150.f, 6.0f, 200.f, 0.25f, 4000.f, 0.75f, 800.f, -2.5f, 150.f, 80.f, 40.f, false, 250.f, 0.f,  2.5f, false, 0.5f, 0.f, 0.f, 3, 0.60f,
      "1950s icon with a gorgeous high-end sheen — lush, breathy vocals without harshness." },
    { "LC-10", "Alpine Gold",   Catalog::lc, 100.f,  2.0f,  9000.f, 0.5f, 12000.f, 2.5f, q2, 500.f,  0.5f, 0.6f, 100.f, 8.5f, 150.f, 0.20f, 4000.f, 0.70f, 600.f, -3.5f, 120.f, 70.f, 40.f, false, 300.f, 0.f,  3.0f, false, 0.5f, 0.f, 0.f, 3, 0.65f,
      "Rarest of the rare — Austrian export tube legend with a fully brass capsule." },
    { "LC-11", "Tokyo 800G",    Catalog::lc, 150.f,  1.0f, 15000.f, 1.0f,  8000.f, 3.0f, q2, 3000.f, 1.5f, 1.0f, 150.f, 6.5f, 200.f, 0.25f, 4000.f, 0.75f, 900.f, -2.5f, 150.f, 80.f, 40.f, false, 250.f, 0.f,  3.0f, false, 0.5f, 0.f, 0.f, 1, 0.40f,
      "Modern Japanese classic; the go-to for pop and hip-hop vocals." },
    { "LC-12", "Tokyo Warm",    Catalog::lc, 100.f,  2.5f,  8000.f, -2.0f,  5000.f, 1.0f, q2, 600.f, -1.0f, 0.7f, 110.f, 7.5f, 150.f, 0.25f, 4000.f, 0.70f, 500.f, -4.0f, 100.f, 60.f, 35.f, false, 300.f, 0.f,  1.5f, false, 0.5f, 0.f, 0.f, 3, 0.80f,
      "Warm, smooth Japanese tube mic from the 1950s. Four-position filter modeled." },
    { "LC-13", "Tokyo Bright",  Catalog::lc, 110.f,  2.0f, 10000.f, 1.0f,  9000.f, 3.0f, q2, 600.f, -0.5f, 0.7f, 120.f, 6.0f, 150.f, 0.25f, 4000.f, 0.70f, 600.f, -3.5f, 100.f, 60.f, 35.f, false, 300.f, 0.f,  2.0f, false, 0.5f, 0.f, 0.f, 2, 0.50f,
      "FET sibling of the Tokyo Warm — slightly brighter, great for dull sources." },
    { "LC-14", "Heyne Edition", Catalog::lc,  80.f,  2.0f, 12000.f, 1.5f, 10000.f, 2.0f, q2, 800.f, -1.0f, 0.7f, 100.f, 8.0f, 150.f, 0.20f, 4000.f, 0.70f, 700.f, -3.0f, 120.f, 70.f, 40.f, false, 300.f, 0.f,  3.0f, false, 0.5f, 0.f, 0.f, 3, 0.55f,
      "Boutique German legend, master-modified edition. Effortless top end." },
    { "LC-15", "Brass Ring",    Catalog::lc, 120.f,  2.0f, 12000.f, 2.0f, 10000.f, 3.0f, 0.6f, 400.f,  1.0f, 0.6f, 130.f, 7.0f, 200.f, 0.25f, 4000.f, 0.75f, 700.f, -3.0f, 150.f, 80.f, 40.f, false, 250.f, 0.f,  2.5f, false, 0.5f, 0.f, 0.f, 2, 0.50f,
      "Original brass-ringed capsule variant — sparkling top with a bit more low-end heft." },
    { "LC-16", "Nylon Ring",    Catalog::lc, 150.f,  0.0f,  8000.f, -1.0f,  9000.f, 1.5f, q2, 500.f,  0.0f, 0.7f, 150.f, 5.5f, 200.f, 0.25f, 4000.f, 0.75f, 800.f, -3.0f, 150.f, 80.f, 40.f, false, 250.f, 0.f,  2.0f, false, 0.5f, 0.f, 0.f, 2, 0.45f,
      "Later neutral-voiced variant — flatter response, works well on many sources." },
    { "LC-17", "Vienna ULS", Catalog::lc, 150.f, 0.5f, 1.1e+04f, -0.5f, 4000.f, 1.5f, 0.8f, 600.f, 0.5f, 0.7f, 140.f, 6.f, 200.f, 0.25f, 4000.f, 0.75f, 800.f, -3.f, 150.f, 75.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 0.f, 0.f, 0, 0.15f,
      "Linear multi-pattern studio condenser, even in every pattern. The safe choice for strings, piano and voice." },
    { "LC-18", "Transformerless", Catalog::lc, 150.f,  0.0f, 12000.f, 1.0f, 10000.f, 2.0f, q2, 700.f, -2.5f, 0.7f, 140.f, 5.5f, 200.f, 0.25f, 4000.f, 0.75f, 800.f, -3.0f, 150.f, 80.f, 40.f, false, 250.f, 0.f,  2.0f, false, 0.5f, 0.f, 0.f, 0, 0.10f,
      "Modern transformerless variant — scooped mids, reduced distortion." },

    // ---- SC — Small Diaphragm Condensers ----
    { "SC-01", "Modular Standard", Catalog::sc, 200.f,  1.0f, 10000.f, 1.0f,  5000.f, 2.0f, q2, 700.f,  0.5f, 0.7f, 200.f, 4.0f, 300.f, 0.30f, 5000.f, 0.85f, 900.f, -2.0f, 150.f, 75.f, 0.f, false, 250.f, 0.f,  1.0f, false, 0.15f, 0.f, 0.f, 2, 0.35f,
      "Modular end-address industry standard; full capsule complement modeled with two high-pass options." },
    { "SC-02", "Boom Pole",     Catalog::sc, 150.f,  0.5f,  8000.f, 1.0f,  4000.f, 3.0f, q1, 300.f, -2.0f, 0.8f, 150.f, 5.0f, 300.f, 0.30f, 5000.f, 0.90f, 900.f, -2.0f, 150.f, 75.f, 0.f, false, 250.f, 0.f,  1.5f, false, 0.55f, 0.f, 0.f, 0, 0.10f,
      "Hollywood-standard shotgun for voice-over and ADR — forgiving off-axis for studio use." },

    // ---- DM — Dynamics ----
    { "DM-01", "Berlin Hyper", Catalog::dm, 130.f, 1.5f, 1.2e+04f, 0.5f, 6000.f, 3.f, 0.9f, 400.f, -1.f, 0.8f, 140.f, 7.f, 300.f, 0.35f, 5000.f, 0.95f, 800.f, -3.f, 150.f, 80.f, 40.f, false, 250.f, 0.f, 0.f, false, 0.65f, 45.f, 1.75e+04f, 2, 0.40f,
      "Wide-range German hypercardioid moving coil: full lows and an open top, a studio favorite on drums, bass and voice." },
    { "DM-02", "Ballad Classic", Catalog::dm, 100.f,  1.0f, 10000.f, -2.0f,  3500.f, 4.5f, 1.2f, 9000.f, -6.0f, 2.0f, 150.f, 4.0f, 300.f, 0.35f, 5000.f, 0.95f, 700.f, -3.0f, 150.f, 80.f, 40.f, false, 250.f, 0.f, -4.0f, false, 0.5f, 0.f, 0.f, 2, 0.40f,
      "Large-diaphragm broadcast dynamic with presence boost and a sharp HF dip — the voice-over staple." },
    { "DM-03", "Kick Vintage '50s", Catalog::dm, 100.f,  2.0f,  6000.f, -4.0f,  2500.f, 3.0f, q1, 600.f, -1.0f, 0.8f,  70.f, 12.0f, 200.f, 0.35f, 5000.f, 0.95f, 900.f, -3.0f, 0.f, 0.f, 0.f, false, 250.f, 0.f, -6.0f, false, 0.5f, 0.f, 0.f, 2, 0.80f,
      "1950s kick classic with a unique tonal character and a big bass resonance — dial it with Proximity EQ." },
    { "DM-04", "Kick Modern",   Catalog::dm, 100.f,  2.5f,  8000.f, -2.0f,  4000.f, 3.5f, q1, 700.f, -1.0f, 0.8f,  60.f, 13.0f, 200.f, 0.35f, 5000.f, 0.95f, 900.f, -2.5f, 0.f, 0.f, 0.f, false, 250.f, 0.f, -6.0f, false, 0.5f, 0.f, 0.f, 2, 0.60f,
      "Later version of the kick classic — filters tuned for a modern kick sound." },
    { "DM-05", "Tom Beige",     Catalog::dm, 120.f,  2.5f,  8000.f, -2.5f,  3000.f, 2.5f, q1, 700.f,  0.0f, 0.8f, 160.f, 6.0f, 300.f, 0.35f, 5000.f, 0.95f, 800.f, -3.0f, 150.f, 80.f, 40.f, false, 250.f, 0.f, -5.0f, false, 0.5f, 0.f, 0.f, 2, 0.60f,
      "1960s beige large-diaphragm dynamic — warmer than current production; a tom and kick favorite." },
    { "DM-06", "Tom Script",    Catalog::dm, 120.f,  2.0f,  7000.f, -3.0f,  3500.f, 2.0f, q1, 500.f,  2.0f, 1.0f, 160.f, 6.0f, 300.f, 0.35f, 5000.f, 0.95f, 800.f, -3.0f, 150.f, 80.f, 40.f, false, 250.f, 0.f, -5.0f, false, 0.5f, 0.f, 0.f, 2, 0.65f,
      "Early script-logo version — slightly more colored than its siblings." },
    { "DM-07", "Tom Black",     Catalog::dm, 120.f,  1.5f, 10000.f,  0.5f,  4000.f, 3.0f, q1, 400.f, -1.0f, 0.8f, 160.f, 6.0f, 300.f, 0.35f, 5000.f, 0.95f, 800.f, -3.0f, 150.f, 80.f, 40.f, false, 250.f, 0.f, -5.0f, false, 0.5f, 0.f, 0.f, 2, 0.40f,
      "Current production black version — brighter and more modern." },
    { "DM-08", "Amp Classic '80s", Catalog::dm, 100.f, -5.0f,  6000.f, -3.0f,  3000.f, 1.5f, q1, 500.f,  0.0f, 0.8f, 180.f, 4.5f, 300.f, 0.35f, 5000.f, 0.95f, 800.f, -3.0f, 150.f, 80.f, 40.f, false, 250.f, 0.f, -5.0f, false, 0.5f, 0.f, 0.f, 2, 0.50f,
      "All-around dynamic that shines on electric guitar — smooth top, controlled lows." },

    // ---- RM — Ribbons ----
    { "RM-01", "BBC Overhead",  Catalog::rm,  80.f,  1.0f,  5000.f, -3.0f,  3000.f, 1.0f, q2, 700.f,  0.0f, 0.7f, 150.f, 10.0f, 200.f, 0.30f, 5000.f, 0.90f, 900.f, -3.0f, 100.f, 60.f, 35.f, false, 300.f, 0.f, -8.0f, false, 1.0f, 0.f, 0.f, 2, 0.60f,
      "Mid-1950s broadcast ribbon with inherent HF roll-off — a drum-overhead classic." },
    { "RM-02", "Broadcast Satin", Catalog::rm, 120.f,  1.0f,  7000.f, -2.0f,  4000.f, 1.5f, q2, 500.f,  0.0f, 0.7f, 120.f, 9.0f, 200.f, 0.30f, 5000.f, 0.90f, 900.f, -3.0f, 100.f, 60.f, 35.f, false, 300.f, 0.f, -7.0f, false, 1.0f, 0.f, 0.f, 2, 0.70f,
      "Iconic desk ribbon, multi-pattern with an acoustical labyrinth — the bright of the pair." },
    { "RM-03", "Broadcast Umber", Catalog::rm, 120.f,  1.5f,  5000.f, -4.5f,  3000.f, 0.5f, q2, 250.f,  1.5f, 0.7f, 120.f, 9.0f, 200.f, 0.30f, 5000.f, 0.90f, 900.f, -3.0f, 100.f, 60.f, 35.f, false, 300.f, 0.f, -7.0f, false, 1.0f, 0.f, 0.f, 2, 0.80f,
      "Same desk ribbon, darker and smoother unit." },
    { "RM-04", "Modern Ribbon", Catalog::rm, 100.f,  0.5f,  9000.f, -1.0f,  5000.f, 2.0f, q2, 200.f, -1.0f, 0.7f, 130.f, 9.0f, 200.f, 0.30f, 5000.f, 0.90f, 1200.f, 2.0f, 100.f, 60.f, 35.f, false, 300.f, 0.f, -6.0f, false, 1.0f, 0.f, 0.f, 2, 0.50f,
      "The ribbon that set the modern standard. Rear side is brighter — set Axis to 180° for the alternate voice." },
    { "RM-05", "Hyper Vintage", Catalog::rm, 100.f,  1.0f,  6000.f, -2.5f,  4000.f, 1.0f, q2, 500.f,  0.0f, 0.7f, 140.f, 9.0f, 200.f, 0.30f, 5000.f, 0.90f, 900.f, -3.0f, 100.f, 60.f, 35.f, false, 300.f, 0.f, -7.0f, false, 0.75f, 0.f, 0.f, 2, 0.60f,
      "1960s hyper-cardioid ribbon with excellent off-axis rejection." },

    // ---- SR — Studio Reference ----
    { "SR-01", "Reference Linear", Catalog::sr, 20.f,  0.f, 20000.f, 0.f,  1000.f, 0.f, q2, 1000.f, 0.f, 0.7f, 100.f, 0.f, 300.f, 0.30f, 5000.f, 0.90f, 900.f,  0.f, 0.f, 0.f, 0.f, false, 250.f, 0.f,  0.f, false, 0.5f, 0.f, 0.f, 0, 0.00f,
      "Ruler-flat 20 Hz - 20 kHz on-axis response with an extremely smooth, well-controlled off-axis response." },
    { "SR-02", "Reference Diffuse", Catalog::sr, 20.f,  0.f, 20000.f, 0.f,  1000.f, 0.f, q2, 1000.f, 0.f, 0.7f, 100.f, 0.f, 300.f, 0.30f, 5000.f, 0.90f, 900.f,  0.f, 0.f, 0.f, 0.f, false, 250.f, 0.f,  0.f, false, 0.05f, 0.f, 0.f, 0, 0.00f,
      "Flat diffuse-field response for room miking and reverberant capture." },
    { "SR-03", "Reference Direct", Catalog::sr, 20.f,  0.f, 20000.f, 0.f,  1000.f, 0.f, q2, 1000.f, 0.f, 0.7f, 100.f, 0.f, 300.f, 0.30f, 5000.f, 0.90f, 900.f,  0.f, 0.f, 0.f, 0.f, false, 250.f, 0.f,  0.f, true,  0.5f, 0.f, 0.f, 0, 0.00f,
      "Unprocessed direct output — pattern, axis, and proximity remain fully adjustable." },

    // ---- 2.0 ----
    { "LC-19", "Hamburg Forty-Nine", Catalog::lc, 90.f, 2.f, 1.1e+04f, -1.5f, 5000.f, 1.5f, 0.6f, 300.f, -0.8f, 0.6f, 110.f, 8.5f, 150.f, 0.2f, 4000.f, 0.7f, 700.f, -3.f, 120.f, 70.f, 40.f, false, 250.f, 0.f, 0.f, false, 0.5f, 25.f, 1.65e+04f, 3, 0.75f,
      "Remote-pattern broadcast tube mic: full, close and very smooth. The mic of the great crooners and jazz singers." },
    { "LC-20", "Gold Bottle FET", Catalog::lc, 80.f, 2.5f, 9000.f, -1.f, 3000.f, 2.2f, 0.8f, 350.f, -2.f, 0.7f, 95.f, 10.f, 150.f, 0.2f, 4000.f, 0.7f, 700.f, -3.f, 140.f, 80.f, 40.f, true, 200.f, -1.f, 0.f, false, 0.5f, 30.f, 1.5e+04f, 2, 0.70f,
      "Transistor version of the Gold Bottle: hard, thick and forward. The standard outside-kick and bass-cab mic." },
    { "LC-21", "Berlin Eighty-Nine", Catalog::lc, 120.f, 0.5f, 1.2e+04f, -1.5f, 2500.f, -0.5f, 0.7f, 500.f, 0.5f, 0.7f, 130.f, 6.f, 150.f, 0.2f, 4000.f, 0.6f, 700.f, -3.f, 160.f, 80.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 25.f, 1.6e+04f, 2, 0.35f,
      "Five-pattern studio condenser with a very even response in every pattern. Unhyped, dense midrange." },
    { "LC-22", "Berlin One-Seventy", Catalog::lc, 100.f, 1.f, 1.4e+04f, -1.f, 8000.f, 0.8f, 0.7f, 400.f, 0.5f, 0.7f, 120.f, 6.f, 150.f, 0.2f, 4000.f, 0.7f, 700.f, -3.f, 100.f, 60.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 20.f, 1.7e+04f, 0, 0.12f,
      "Transformerless large condenser: silky, polite and full. Loved on strings, sax and bright voices." },
    { "LC-23", "Rhine VM", Catalog::lc, 90.f, 1.5f, 1.2e+04f, 2.f, 7000.f, 1.2f, 0.7f, 700.f, -0.8f, 0.7f, 110.f, 7.5f, 150.f, 0.2f, 4000.f, 0.7f, 700.f, -3.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 20.f, 0.f, 1, 0.40f,
      "Hand-built German tube flagship: huge, open and detailed, with an expensive sounding air." },
    { "LC-24", "California Gold", Catalog::lc, 80.f, 2.f, 1.1e+04f, 3.f, 1.2e+04f, 1.5f, 0.7f, 450.f, -1.2f, 0.7f, 110.f, 8.f, 150.f, 0.2f, 4000.f, 0.7f, 700.f, -3.f, 100.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 18.f, 0.f, 3, 0.55f,
      "Boutique Californian tube reference: big lows, vivid air and little in the way of the voice." },
    { "LC-25", "Abbey Red", Catalog::lc, 100.f, 2.2f, 9500.f, 1.f, 3500.f, 1.2f, 0.7f, 300.f, 0.8f, 0.7f, 120.f, 8.5f, 150.f, 0.2f, 4000.f, 0.7f, 700.f, -3.f, 90.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 25.f, 1.7e+04f, 3, 0.85f,
      "British mic with a tube preamp in its body: warm, rich and driven, a vocal chain in one piece." },
    { "LC-26", "Karlsruhe Vocal", Catalog::lc, 100.f, 0.5f, 1.2e+04f, 0.8f, 6500.f, 1.f, 0.7f, 800.f, 0.f, 0.7f, 120.f, 5.f, 150.f, 0.2f, 6000.f, 0.85f, 700.f, -3.f, 80.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 25.f, 0.f, 0, 0.08f,
      "Vocal mic from a small-capsule maker: clean, natural and quick, no added size and no harshness." },
    { "LC-27", "Tokyo Rectangle", Catalog::lc, 70.f, 0.8f, 1.5e+04f, 1.5f, 7000.f, 0.6f, 0.7f, 500.f, -0.5f, 0.7f, 110.f, 6.5f, 150.f, 0.2f, 4000.f, 0.7f, 700.f, -3.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 18.f, 0.f, 0, 0.06f,
      "Four rectangular diaphragms working as one: extreme detail and very low noise. Voice and acoustic guitar up close." },
    { "LC-28", "Tokyo Two-Way", Catalog::lc, 40.f, 1.f, 1.6e+04f, 1.f, 4000.f, -0.5f, 0.7f, 1000.f, 0.3f, 0.7f, 110.f, 5.5f, 150.f, 0.2f, 7000.f, 0.9f, 700.f, -3.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 16.f, 0.f, 0, 0.05f,
      "Two capsules, one for the lows and one for the highs: flat to the edges of hearing. Orchestra, piano, room." },
    { "LC-29", "Blue Bottle", Catalog::lc, 90.f, 2.f, 9000.f, 0.5f, 5000.f, 2.f, 0.8f, 350.f, 0.8f, 0.7f, 110.f, 8.5f, 150.f, 0.2f, 4000.f, 0.7f, 700.f, -3.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 25.f, 1.75e+04f, 3, 0.60f,
      "Tube mic with changeable lollipop capsules, here the big cardioid: lush lows and a forward upper mid." },
    { "SC-03", "Berlin Tube Pencil", Catalog::sc, 150.f, 1.2f, 1e+04f, 0.8f, 7000.f, 1.f, 0.7f, 400.f, 0.3f, 0.7f, 170.f, 5.f, 300.f, 0.3f, 5000.f, 0.85f, 900.f, -2.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 30.f, 1.75e+04f, 3, 0.50f,
      "1950s miniature tube cardioid: sweet, round transients. Acoustic guitar, overheads, strings." },
    { "SC-04", "Berlin Eighty-Four", Catalog::sc, 180.f, 0.5f, 1.1e+04f, 0.5f, 8000.f, 1.f, 0.8f, 600.f, 0.3f, 0.7f, 180.f, 5.f, 300.f, 0.3f, 5000.f, 0.85f, 900.f, -2.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 35.f, 1.85e+04f, 2, 0.35f,
      "The small condenser other small condensers are compared with: flat, smooth off axis, never harsh." },
    { "SC-05", "Karlsruhe Tube", Catalog::sc, 150.f, 1.f, 9000.f, 1.5f, 6000.f, 1.2f, 0.7f, 500.f, 0.f, 0.7f, 170.f, 4.5f, 300.f, 0.3f, 5000.f, 0.85f, 900.f, -2.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 30.f, 0.f, 1, 0.45f,
      "Vintage tube small condenser with an airy, delicate top end. Beautiful on strings and drum overheads." },
    { "SC-06", "Karlsruhe Four", Catalog::sc, 180.f, 0.f, 1.2e+04f, 0.6f, 9000.f, 0.8f, 0.8f, 700.f, 0.f, 0.7f, 190.f, 4.f, 300.f, 0.3f, 8000.f, 0.95f, 1000.f, -1.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 35.f, 0.f, 0, 0.05f,
      "Modular classical-recording standard: neutral, transparent and the same sound from every side." },
    { "SC-07", "Danish Omni", Catalog::sc, 40.f, 0.3f, 1.3e+04f, 1.2f, 1e+04f, 1.f, 0.7f, 1000.f, 0.f, 0.7f, 100.f, 0.f, 100.f, 1.f, 6000.f, 1.f, 8000.f, -3.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.03f, 12.f, 0.f, 0, 0.03f,
      "Precision omni from the measurement world: deep, true lows and an open top. Choir, piano, room." },
    { "SC-08", "Danish Cardioid", Catalog::sc, 140.f, -0.5f, 1.2e+04f, 0.8f, 1e+04f, 1.2f, 0.8f, 800.f, 0.f, 0.7f, 190.f, 5.f, 300.f, 0.3f, 8000.f, 0.95f, 1200.f, -1.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 40.f, 0.f, 0, 0.03f,
      "Precision cardioid with linear off-axis sound. Close work on acoustic instruments without color." },
    { "SC-09", "Vienna Tube Pencil", Catalog::sc, 160.f, 0.8f, 9500.f, 2.f, 1.1e+04f, 1.5f, 0.8f, 450.f, -0.5f, 0.7f, 170.f, 4.5f, 300.f, 0.3f, 5000.f, 0.85f, 900.f, -2.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 35.f, 0.f, 1, 0.50f,
      "Austrian tube pencil with a brass-ring style sheen: sparkling cymbals and steel strings." },
    { "SC-10", "Santa Cruz Side", Catalog::sc, 170.f, 0.f, 1e+04f, 1.f, 5000.f, 1.8f, 0.8f, 400.f, -0.8f, 0.8f, 180.f, 4.f, 300.f, 0.3f, 5000.f, 0.85f, 900.f, -2.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 40.f, 1.85e+04f, 2, 0.35f,
      "Side-address drum specialist made for close miking: fast snare and tom attack, tight lows." },
    { "SC-11", "Hanover Forty", Catalog::sc, 120.f, 0.3f, 1.4e+04f, 0.3f, 9000.f, 0.5f, 0.8f, 600.f, 0.f, 0.7f, 170.f, 4.f, 300.f, 0.3f, 8000.f, 0.95f, 900.f, -2.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 40.f, 0.f, 0, 0.03f,
      "RF condenser with a push-pull capsule: extremely clean and quiet. Classical spot mic and foley." },
    { "SC-12", "Berlin Sphere", Catalog::sc, 50.f, 0.5f, 9000.f, 3.f, 6000.f, 2.f, 0.6f, 500.f, 0.f, 0.7f, 100.f, 0.f, 100.f, 1.f, 3000.f, 1.9f, 5000.f, -4.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.05f, 15.f, 0.f, 3, 0.45f,
      "Tube omni with the capsule set in a sphere: lifted top, solid lows. The main-array sound of film scoring." },
    { "DM-09", "Broadcast Twenty", Catalog::dm, 80.f, 0.5f, 9000.f, -0.5f, 4500.f, 1.5f, 1.f, 350.f, -0.5f, 0.8f, 80.f, 1.5f, 300.f, 0.35f, 6000.f, 0.85f, 800.f, -3.f, 120.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 42.f, 1.7e+04f, 2, 0.35f,
      "Large-diaphragm broadcast dynamic with almost no proximity effect: even, full and calm at any distance." },
    { "DM-10", "Hanover Gold", Catalog::dm, 120.f, 1.f, 1e+04f, 1.2f, 6500.f, 2.5f, 0.8f, 700.f, -0.5f, 0.8f, 150.f, 5.5f, 300.f, 0.35f, 7000.f, 0.85f, 800.f, -3.f, 150.f, 80.f, 40.f, false, 250.f, 0.f, 0.f, false, 0.68f, 30.f, 1.9e+04f, 2, 0.35f,
      "The dynamic that sounds like a condenser: supercardioid, extended, precise. Snare, cabs, voice." },
    { "DM-11", "Motown Gun", Catalog::dm, 140.f, 1.2f, 8000.f, -2.f, 3800.f, 3.f, 0.8f, 500.f, 1.f, 0.8f, 110.f, 2.5f, 300.f, 0.35f, 5000.f, 0.95f, 800.f, -3.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.5f, 45.f, 1.4e+04f, 2, 0.75f,
      "Heavy 1960s American dynamic, heard on countless soul records: thick mids and a hard, musical edge." },
    { "RM-06", "Hollywood Forty-Four", Catalog::rm, 90.f, 2.5f, 6000.f, -3.5f, 2500.f, 0.8f, 0.6f, 350.f, 0.8f, 0.6f, 110.f, 12.f, 200.f, 0.3f, 5000.f, 0.9f, 900.f, -3.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 1.f, 28.f, 1.35e+04f, 2, 0.85f,
      "The big Hollywood ribbon: enormous lows and a dark, velvet top. Voices, brass and strings with size." },
    { "RM-07", "Hollywood Skunk", Catalog::rm, 110.f, 1.5f, 6500.f, -2.5f, 3500.f, 1.5f, 0.7f, 400.f, 0.5f, 0.7f, 120.f, 8.f, 200.f, 0.3f, 5000.f, 0.9f, 900.f, -3.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 0.62f, 35.f, 1.45e+04f, 2, 0.75f,
      "Rare film-stage supercardioid ribbon: vintage warmth with rejection. Kick, horns, guitar cabs." },
    { "RM-08", "Pasadena Ribbon", Catalog::rm, 80.f, 1.8f, 8000.f, -1.8f, 5000.f, 0.5f, 0.7f, 300.f, 0.3f, 0.7f, 110.f, 11.f, 200.f, 0.3f, 5000.f, 0.9f, 900.f, -3.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 1.f, 22.f, 1.6e+04f, 2, 0.55f,
      "Modern ribbon with a large old-style element: open and natural with deep lows. Overheads and room." },
    { "RM-09", "Heilbronn Eight", Catalog::rm, 120.f, 0.5f, 1.1e+04f, 0.8f, 7000.f, 1.5f, 0.8f, 300.f, -0.5f, 0.7f, 150.f, 8.f, 200.f, 0.3f, 5000.f, 0.9f, 900.f, -3.f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 1.f, 40.f, 1.7e+04f, 2, 0.45f,
      "Double-ribbon figure-8, the brightest of the ribbons: light, detailed, and the ideal side mic for M/S." },
    { "RM-10", "Burbank Tube Ribbon", Catalog::rm, 90.f, 1.8f, 9500.f, 0.3f, 4500.f, 1.6f, 0.7f, 250.f, -0.5f, 0.7f, 120.f, 9.5f, 200.f, 0.3f, 5000.f, 0.9f, 1200.f, 1.5f, 0.f, 0.f, 0.f, false, 250.f, 0.f, 0.f, false, 1.f, 28.f, 1.65e+04f, 3, 0.75f,
      "Active ribbon with a tube head amp: the smooth ribbon top with condenser size and level." },
}};

inline const MicModelData& model (int index)
{
    const auto i = (std::size_t) (index < 0 ? 0 : (index >= kNumModels ? kNumModels - 1 : index));
    return models[i];
}

} // namespace Catalog
