#include "Arbiter.hpp"
#include <unordered_set>
#include <cmath>

// Joins packets from side A and side B by their sequence numbers,
// creating a map from sequence number to ArrivalPair (arrival times from both sides).
std::unordered_map<uint32_t, Arbiter::ArrivalPair>
Arbiter::joinBySeq(const std::vector<Packet>& a, const std::vector<Packet>& b) {
    std::unordered_map<uint32_t, ArrivalPair> map;
    map.reserve(a.size() + b.size());

    for (const auto& p : a) {
        auto& entry = map[p.seqNum()];
        entry.aNs = p.arrivalNs();
    }
    for (const auto& p : b) {
        auto& entry = map[p.seqNum()];
        entry.bNs = p.arrivalNs();
    }
    return map;
}

// Computes statistics comparing packets from side A and side B.
Stats Arbiter::compute(const std::vector<Packet>& sideA, const std::vector<Packet>& sideB) const {
    Stats s;
    // Records how many packets were captured on each side
    s.totalA = sideA.size();
    s.totalB = sideB.size();

    // Build sets of sequence numbers for uniqueness checks
    std::unordered_set<uint32_t> setA, setB;
    setA.reserve(sideA.size());
    setB.reserve(sideB.size());
    for (const auto& p : sideA) setA.insert(p.seqNum());
    for (const auto& p : sideB) setB.insert(p.seqNum());

    // Unique counts
    for (auto seq : setA) if (!setB.contains(seq)) s.uniqueA++;
    for (auto seq : setB) if (!setA.contains(seq)) s.uniqueB++;
    // for (auto seq : setA) if (setB.count(seq) == 0) s.uniqueA++;
    // for (auto seq : setB) if (setA.count(seq) == 0) s.uniqueB++;

    // Join and compare arrival times for matching seqs
    auto pairs = joinBySeq(sideA, sideB);
    // Compare arrival times.
    // If side A's packet arrived before side B's, increment A's faster count and accumulate time difference.
    // Vice versa for side B.
    for (const auto& [seq, ap] : pairs) {
        bool hasA = (ap.aNs != 0);
        bool hasB = (ap.bNs != 0);
        if (!(hasA && hasB)) continue;

        if (ap.aNs < ap.bNs) {
            s.aFasterCount++;
            s.aFasterSumNs += static_cast<long double>(ap.bNs - ap.aNs);
        } else if (ap.bNs < ap.aNs) {
            s.bFasterCount++;
            s.bFasterSumNs += static_cast<long double>(ap.aNs - ap.bNs);
        }
        // equal arrival times are ignored in faster counts
    }

    return s;
}