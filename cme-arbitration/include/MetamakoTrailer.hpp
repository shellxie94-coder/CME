#pragma once
#include <cstdint>
#include <stdexcept>

// Metamako trailer parser utility.
struct MetamakoTrailer {
    static constexpr size_t TRAILER_LEN = 20;

    static uint32_t readLE32(const uint8_t* p) {
        return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
    }

    // Extracts arrival timestamp in nanoseconds from Metamako trailer.
    static uint64_t extractArrivalNs(const uint8_t* trailer, size_t len) {
        if (len < TRAILER_LEN) throw std::runtime_error("Metamako trailer too short");
        const uint8_t* secondsPtr = trailer + 8;
        const uint8_t* nanosPtr   = trailer + 12;
        uint64_t seconds = readLE32(secondsPtr);
        uint64_t nanos   = readLE32(nanosPtr);
        return seconds * 1'000'000'000ULL + nanos;
    }
};