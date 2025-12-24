#pragma once
#include "Packet.hpp"
#include "Stats.hpp"
#include <vector>
#include <unordered_map>
#include <cstdint>

// Arbiter class: compares packets from two sides and computes statistics.
class Arbiter {
public:
    Stats compute(const std::vector<Packet>& sideA, const std::vector<Packet>& sideB) const;

private:
    struct ArrivalPair { uint64_t aNs; uint64_t bNs; };
    static std::unordered_map<uint32_t, ArrivalPair> joinBySeq(const std::vector<Packet>& a, const std::vector<Packet>& b);
};