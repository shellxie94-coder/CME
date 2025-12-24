#pragma once
#include <cstdint>
#include <string>
#include <iostream>

// Statistics structure: holds various computed statistics about packet comparisons.
struct Stats {
    uint64_t totalA = 0;
    uint64_t totalB = 0;
    uint64_t uniqueA = 0;
    uint64_t uniqueB = 0;
    uint64_t aFasterCount = 0;
    uint64_t bFasterCount = 0;
    long double aFasterSumNs = 0.0L;
    long double bFasterSumNs = 0.0L;
    // Prints the statistics to the provided output stream.
    void print(std::ostream& os) const {
        os << "Total packets side A: " << totalA << "\n";
        os << "Total packets side B: " << totalB << "\n";
        os << "Packets unique to A: " << uniqueA << "\n";
        os << "Packets unique to B: " << uniqueB << "\n";
        os << "A faster than B: " << aFasterCount << "\n";
        os << "B faster than A: " << bFasterCount << "\n";
        long double aAvg = (aFasterCount ? aFasterSumNs / aFasterCount : 0.0L);
        long double bAvg = (bFasterCount ? bFasterSumNs / bFasterCount : 0.0L);
        os << "Average speed advantage A (ns): " << static_cast<long double>(aAvg) << "\n";
        os << "Average speed advantage B (ns): " << static_cast<long double>(bAvg) << "\n";
    }
};