#pragma once
#include <cstdint>
#include <string>

enum class Side : uint8_t { A = 0, B = 1, Unknown = 2 };

// Packet class: represents a network packet with relevant metadata.
class Packet {
public:
    Packet(Side side, uint32_t seqNum, uint64_t arrivalNs, std::string file, uint32_t capLen)
        : side_(side), seqNum_(seqNum), arrivalNs_(arrivalNs), file_(std::move(file)), capLen_(capLen) {}

    Side side() const noexcept { return side_; }
    uint32_t seqNum() const noexcept { return seqNum_; }
    uint64_t arrivalNs() const noexcept { return arrivalNs_; }
    const std::string& sourceFile() const noexcept { return file_; }
    uint32_t captureLength() const noexcept { return capLen_; }

private:
    Side side_;
    uint32_t seqNum_;
    uint64_t arrivalNs_;
    std::string file_;
    uint32_t capLen_;
};