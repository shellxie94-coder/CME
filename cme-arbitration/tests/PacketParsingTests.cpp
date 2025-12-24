#include <gtest/gtest.h>
#include "MetamakoTrailer.hpp"

// Test for Metamako trailer parsing.
TEST(Metamako, TrailerParsing) {
    uint8_t trailer[MetamakoTrailer::TRAILER_LEN] = {0};
    // seconds at offset 8: 2
    trailer[8] = 0x02; trailer[9] = 0x00; trailer[10] = 0x00; trailer[11] = 0x00;
    // nanos at offset 12: 100
    trailer[12] = 0x64; trailer[13] = 0x00; trailer[14] = 0x00; trailer[15] = 0x00;

    uint64_t ns = MetamakoTrailer::extractArrivalNs(trailer, sizeof(trailer));
    std::cout << "Extracted arrival ns: " << ns << std::endl;
    EXPECT_EQ(ns, 2ULL * 1'000'000'000ULL + 100ULL);
}