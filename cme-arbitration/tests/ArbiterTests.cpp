#include <gtest/gtest.h>
#include "Arbiter.hpp"
#include "Packet.hpp"
#include <iostream>

// Basic test of Arbiter compute function with known packets.
TEST(Arbitration, BasicCountsAndDeltas) {
    std::vector<Packet> A{
        Packet(Side::A, 1, 1000, "f", 0),
        Packet(Side::A, 2, 2000, "f", 0),
        Packet(Side::A, 3, 5000, "f", 0),
    };
    std::vector<Packet> B{
        Packet(Side::B, 1, 1500, "f", 0), // B slower by 500
        Packet(Side::B, 2, 1500, "f", 0), // B faster by 500
        Packet(Side::B, 4, 6000, "f", 0), // unique to B
    };

    Arbiter arb;
    Stats s = arb.compute(A, B);
    std::cout << "Stats: " << s.totalA << ", " << s.totalB << ", " << s.uniqueA << ", " << s.uniqueB << std::endl;
    std::cout << "Faster counts: A=" << s.aFasterCount << ", B=" << s.bFasterCount << std::endl;
    std::cout << "Faster sums: A=" << s.aFasterSumNs << ", B=" << s.bFasterSumNs << std::endl;
    EXPECT_EQ(s.totalA, 3u);
    EXPECT_EQ(s.totalB, 3u);
    EXPECT_EQ(s.uniqueA, 1u); // seq 3 unique to A
    EXPECT_EQ(s.uniqueB, 1u); // seq 4 unique to B
    EXPECT_EQ(s.aFasterCount, 1u); // seq 1
    EXPECT_EQ(s.bFasterCount, 1u); // seq 2
    EXPECT_DOUBLE_EQ(static_cast<double>(s.aFasterSumNs), 500.0);
    EXPECT_DOUBLE_EQ(static_cast<double>(s.bFasterSumNs), 500.0);
}