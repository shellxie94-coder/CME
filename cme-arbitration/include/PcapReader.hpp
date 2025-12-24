#pragma once
#include "Packet.hpp"
#include <vector>
#include <string>

// PcapReader class: reads pcap files and extracts packets for side A and B.
class PcapReader {
public:
    explicit PcapReader(uint16_t portA = 14310, uint16_t portB = 15310);
    void readDirectory(const std::string& dirPath);
    const std::vector<Packet>& sideA() const noexcept { return sideA_; }
    const std::vector<Packet>& sideB() const noexcept { return sideB_; }


    // Extracts arrival timestamp in nanoseconds from Metamako trailer.
    static uint64_t extractArrivalNs(const uint8_t* t)
    {
        return ((uint64_t)t[8]  << 56) |
            ((uint64_t)t[9]  << 48) |
            ((uint64_t)t[10] << 40) |
            ((uint64_t)t[11] << 32) |
            ((uint64_t)t[12] << 24) |
            ((uint64_t)t[13] << 16) |
            ((uint64_t)t[14] << 8)  |
            ((uint64_t)t[15]);
    }
private:
    void readFile(const std::string& filePath);
    static bool isPcapFile(const std::string& name);

    uint16_t portA_;
    uint16_t portB_;
    std::vector<Packet> sideA_;
    std::vector<Packet> sideB_;
};