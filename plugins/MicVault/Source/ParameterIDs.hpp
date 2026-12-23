#pragma once

// MicVault parameter IDs — must match .ideas/parameter-spec.md exactly.

namespace ParameterIDs
{
    constexpr const char* micModel    = "micModel";
    constexpr const char* pattern     = "pattern";
    constexpr const char* axis        = "axis";
    constexpr const char* onDist      = "onDist";
    constexpr const char* offDist     = "offDist";
    constexpr const char* proximityEQ = "proximityEQ";
    constexpr const char* lowCut      = "lowCut";
    constexpr const char* pad         = "pad";
    constexpr const char* outputGain  = "outputGain";
    constexpr const char* mix         = "mix";
    constexpr const char* phaseInvert = "phaseInvert";
    constexpr const char* oacEnable   = "oacEnable";
    constexpr const char* oacAuto     = "oacAuto";
    constexpr const char* oacReverse  = "oacReverse";
    constexpr const char* oacPattern  = "oacPattern";
    constexpr const char* colour      = "colour";     // 2.0
}
