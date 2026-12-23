#pragma once

#include <array>
#include <cmath>

namespace mv
{

// RT-safe direct-form biquad. Coefficients are written in place — no heap
// allocation, so updates from the audio thread are legal.
struct Biquad
{
    double b0 = 1.0, b1 = 0.0, b2 = 0.0, a1 = 0.0, a2 = 0.0;
    float  x1 = 0.0f, x2 = 0.0f, y1 = 0.0f, y2 = 0.0f;

    void reset() noexcept { x1 = x2 = y1 = y2 = 0.0f; }

    // Pass-through without touching the state: a stage that switches off or is
    // recomputed must not restart (it clicked while a knob was turned).
    void setIdentity() noexcept { b0 = 1.0; b1 = b2 = a1 = a2 = 0.0; }

    float processSample (float x) noexcept
    {
        const double y = b0 * (double) x + b1 * (double) x1 + b2 * (double) x2
                       - a1 * (double) y1 - a2 * (double) y2;
        x2 = x1; x1 = x;
        y2 = y1; y1 = (float) y;
        return y1;
    }

    // RBJ audio EQ cookbook, shelf slope S = 1 (Q acts as a resonance trim).
    void setLowShelf (double fs, double f0, double gainDb, double Q = 0.707) noexcept
    {
        const double A     = std::pow (10.0, gainDb / 40.0);
        const double w0    = 2.0 * 3.14159265358979323846 * juceLimit (f0) / fs;
        const double cw    = std::cos (w0), sw = std::sin (w0);
        const double alpha = sw / 2.0 * std::sqrt (2.0) * (0.707 / std::max (0.05, Q));
        const double sqA   = 2.0 * std::sqrt (A) * alpha;
        const double a0    = (A + 1.0) + (A - 1.0) * cw + sqA;

        b0 = (A * ((A + 1.0) - (A - 1.0) * cw + sqA)) / a0;
        b1 = (2.0 * A * ((A - 1.0) - (A + 1.0) * cw)) / a0;
        b2 = (A * ((A + 1.0) - (A - 1.0) * cw - sqA)) / a0;
        a1 = -(2.0 * ((A - 1.0) + (A + 1.0) * cw)) / a0;
        a2 = ((A + 1.0) + (A - 1.0) * cw - sqA) / a0;
    }

    void setHighShelf (double fs, double f0, double gainDb, double Q = 0.707) noexcept
    {
        const double A     = std::pow (10.0, gainDb / 40.0);
        const double w0    = 2.0 * 3.14159265358979323846 * juceLimit (f0) / fs;
        const double cw    = std::cos (w0), sw = std::sin (w0);
        const double alpha = sw / 2.0 * std::sqrt (2.0) * (0.707 / std::max (0.05, Q));
        const double sqA   = 2.0 * std::sqrt (A) * alpha;
        const double a0    = (A + 1.0) - (A - 1.0) * cw + sqA;

        b0 = (A * ((A + 1.0) + (A - 1.0) * cw + sqA)) / a0;
        b1 = (-2.0 * A * ((A - 1.0) + (A + 1.0) * cw)) / a0;
        b2 = (A * ((A + 1.0) + (A - 1.0) * cw - sqA)) / a0;
        a1 = (2.0 * ((A - 1.0) - (A + 1.0) * cw)) / a0;
        a2 = ((A + 1.0) - (A - 1.0) * cw - sqA) / a0;
    }

    void setPeaking (double fs, double f0, double gainDb, double Q) noexcept
    {
        const double A     = std::pow (10.0, gainDb / 40.0);
        const double w0    = 2.0 * 3.14159265358979323846 * juceLimit (f0) / fs;
        const double cw    = std::cos (w0), sw = std::sin (w0);
        const double alpha = sw / (2.0 * std::max (0.05, Q));

        b0 = (1.0 + alpha * A) / (1.0 + alpha / A);
        b1 = (-2.0 * cw) / (1.0 + alpha / A);
        b2 = (1.0 - alpha * A) / (1.0 + alpha / A);
        a1 = (-2.0 * cw) / (1.0 + alpha / A);
        a2 = (1.0 - alpha / A) / (1.0 + alpha / A);
    }

    void setLowPass (double fs, double f0, double Q = 0.707) noexcept
    {
        const double w0    = 2.0 * 3.14159265358979323846 * std::min (juceLimit (f0), fs * 0.45) / fs;
        const double cw    = std::cos (w0), sw = std::sin (w0);
        const double alpha = sw / (2.0 * std::max (0.05, Q));

        b0 = (1.0 - cw) * 0.5 / (1.0 + alpha);
        b1 = (1.0 - cw) / (1.0 + alpha);
        b2 = b0;
        a1 = -(2.0 * cw) / (1.0 + alpha);
        a2 =  (1.0 - alpha) / (1.0 + alpha);
    }

    void setHighPass (double fs, double f0, double Q = 0.707) noexcept
    {
        const double w0    = 2.0 * 3.14159265358979323846 * juceLimit (f0) / fs;
        const double cw    = std::cos (w0), sw = std::sin (w0);
        const double alpha = sw / (2.0 * std::max (0.05, Q));

        // (1.0 had these wrong: its low cut raised the lows by some 40 dB)
        b0 =  (1.0 + cw) * 0.5 / (1.0 + alpha);
        b1 = -(1.0 + cw) / (1.0 + alpha);
        b2 =  b0;
        a1 = -(2.0 * cw) / (1.0 + alpha);
        a2 =  (1.0 - alpha) / (1.0 + alpha);
    }

private:
    static double juceLimit (double f) noexcept { return f < 10.0 ? 10.0 : (f > 20000.0 ? 20000.0 : f); }
};

// The electronics behind the capsule. Only what the circuit ADDS runs through
// here, so amount 0 is the untouched signal, bit for bit.
struct Circuit
{
    Biquad weight, unweight, block, blockT;

    void prepare (double fs) noexcept
    {
        weight.setLowShelf (fs, 150.0, 6.0);      // iron saturates on the lows first
        unweight.setLowShelf (fs, 150.0, -6.0);
        block.setHighPass (fs, 10.0);             // the tube curve makes DC
        blockT.setHighPass (fs, 10.0);
        weight.reset(); unweight.reset(); block.reset(); blockT.reset();
    }

    float process (float x, int kind, float amount) noexcept
    {
        float y = x;
        if ((kind & 1) != 0)                      // tube: mostly 2nd harmonic
        {
            constexpr float bias = 0.3f, tb = 0.29131261f, slope = 1.5f * (1.0f - tb * tb);
            const float shape = (std::tanh (1.5f * x + bias) - tb) / slope;
            y += amount * block.processSample (shape - x);
        }
        if ((kind & 2) != 0)                      // transformer: 3rd harmonic, low end first
        {
            const float w = weight.processSample (y);
            y += amount * blockT.processSample (unweight.processSample (std::tanh (1.6f * w) / 1.6f - w));
        }
        return y;
    }
};

} // namespace mv
