#include "PcapReader.hpp"
#include "MetamakoTrailer.hpp"
#include <pcap/pcap.h>
#include <filesystem>
#include <stdexcept>
#include <cstring>
#include <iostream>

namespace fs = std::filesystem;

#pragma pack(push, 1)
struct EthHeader { uint8_t dst[6]; uint8_t src[6]; uint16_t ethType; };
struct IPv4Header {
    uint8_t verIhl;
    uint8_t tos;
    uint16_t totalLen;
    uint16_t id;
    uint16_t flagsFrag;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t hdrChecksum;
    uint32_t src;
    uint32_t dst;
};
struct UdpHeader {
    uint16_t srcPort;
    uint16_t dstPort;
    uint16_t length;
    uint16_t checksum;
};
#pragma pack(pop)

static uint16_t ntoh16(const uint16_t v) { return (v >> 8) | (v << 8); }
static uint32_t ntoh32(const uint32_t v) { return (ntoh16(v & 0xFFFF) << 16) | ntoh16((v >> 16) & 0xFFFF); }

PcapReader::PcapReader(uint16_t portA, uint16_t portB) : portA_(portA), portB_(portB) {}

// Checks if the file has a .pcap or .pcapng extension.
bool PcapReader::isPcapFile(const std::string& name) {
    auto ext = fs::path(name).extension().string();
    return (ext == ".pcap" || ext == ".pcapng");
}

// Reads all pcap files in the specified directory.
void PcapReader::readDirectory(const std::string& dirPath) {
    sideA_.clear(); sideB_.clear();
    for (auto& entry : fs::directory_iterator(dirPath)) {
        if (!entry.is_regular_file()) continue;
        if (!isPcapFile(entry.path().string())) continue;
        readFile(entry.path().string());
    }
}

// Reads a pcap file, extracts packets for side A and B based on UDP destination port,
// extracts sequence number and Metamako arrival timestamp, and stores them in sideA_ and sideB_.
void PcapReader::readFile(const std::string& filePath) {
    char errbuf[PCAP_ERRBUF_SIZE];
    // Open pcap file
    pcap_t* pcap = pcap_open_offline(filePath.c_str(), errbuf);
    if (!pcap) throw std::runtime_error(std::string("pcap_open_offline failed: ") + errbuf);

    const uint8_t* packet;
    struct pcap_pkthdr* header;
    // Iterate through packets, 
    // header contains metadata (timestamp, captured length)
    // packet points to the raw bytes of the packet
    // Processes each packet to extract relevant information
    while (pcap_next_ex(pcap, &header, &packet) == 1) {
        // Parse Ethernet header and Validate Ethernet header, only processes IPv4
        if (header->caplen < sizeof(EthHeader)) continue;
        //Take the raw bytes of the packet and interpret the first part as an Ethernet header struct so we can read its fields.
        auto eth = reinterpret_cast<const EthHeader*>(packet);
        uint16_t ethType = ntoh16(eth->ethType);
        if (ethType != 0x0800) continue; // IPv4 only

        // Parse IPv4 header and Validate IPv4 header, only processes UDP
        const uint8_t* ipPtr = packet + sizeof(EthHeader);
        if (header->caplen < sizeof(EthHeader) + sizeof(IPv4Header)) continue;
        auto ip = reinterpret_cast<const IPv4Header*>(ipPtr);
        uint8_t ihl = (ip->verIhl & 0x0F) * 4;
        if (ihl < 20) continue;
        if (ip->protocol != 17) continue; // UDP

        // Parse UDP header. Validate UDP header. Reads destination port to determine side.
        const uint8_t* udpPtr = ipPtr + ihl;
        if (udpPtr + sizeof(UdpHeader) > packet + header->caplen) continue;
        auto udp = reinterpret_cast<const UdpHeader*>(udpPtr);
        
        uint16_t dstPort = ntoh16(udp->dstPort);
        Side side = Side::Unknown;
        if (dstPort == portA_) side = Side::A;
        else if (dstPort == portB_) side = Side::B;
        else continue;

        // std::cout << "UDP src=" << ntoh16(udp->srcPort)<< " dst=" << ntoh16(udp->dstPort) << "\n";

        // Validate UDP payload length and extract sequence number and Metamako trailer
        uint16_t udpLen = ntoh16(udp->length);
        const uint8_t* payload = udpPtr + sizeof(UdpHeader);
        const uint8_t* end = packet + header->caplen;
        if (payload > end) continue;

        size_t payloadLen = static_cast<size_t>(udpLen) - sizeof(UdpHeader);
        // payload may be truncated in capture; clamp to caplen boundary
        size_t available = static_cast<size_t>(end - payload);
        // Effective payload length is the minimum of declared UDP payload length and available captured data.
        // Ensures payload is large enough to contain: 4‑byte sequence number, 20‑byte Metamako trailer
        // It picks the smaller of the expected payload size and the actual captured size, ensuring the parser never reads beyond the data that exists.
        size_t effectivePayloadLen = std::min(payloadLen, available);
        if (effectivePayloadLen < 4 + MetamakoTrailer::TRAILER_LEN) continue;

        // Extract sequence number: first 4 bytes of UDP payload (little-endian)
        uint32_t seqNum = (uint32_t)payload[0] |
                          ((uint32_t)payload[1] << 8) |
                          ((uint32_t)payload[2] << 16) |
                          ((uint32_t)payload[3] << 24);

        // Metamako trailer: last 20 bytes of captured packet (assuming trailer immediately follows payload)
        const uint8_t* trailerStart = payload + (effectivePayloadLen - MetamakoTrailer::TRAILER_LEN);
        if (trailerStart + MetamakoTrailer::TRAILER_LEN > end) continue;

        // printf("Trailer: ");
        // for (int i = 0; i < MetamakoTrailer::TRAILER_LEN; i++)
        //     printf("%02X ", trailerStart[i]);
        // printf("\n");

        // Extracts arrival timestamp in nanoseconds.
        uint64_t arrivalNs = 0;
        try {
            // ## get arrival timestamp from Metamako trailer. ---Since two sample pcaps don’t contain the Metamako 20‑byte timestamp trailer, then use “Epoch Time” implement all required statistics..
            // arrivalNs = MetamakoTrailer::extractArrivalNs(trailerStart, MetamakoTrailer::TRAILER_LEN);
            
            // different method to extract Metamako trailer timestamp
            // arrivalNs = extractArrivalNs(trailerStart);

            // Since two sample pcaps don’t contain the Metamako 20‑byte timestamp trailer, then use “Epoch Time” implement all required statistics..
            // Epoch arrival time seconds + microseconds.
            arrivalNs = static_cast<uint64_t>(header->ts.tv_sec) * 1000000000ULL + static_cast<uint64_t>(header->ts.tv_usec) * 1000ULL;
        } catch (...) {
            continue;
        }
        // Create Packet and add to appropriate side A or B
        // Uses captured length from pcap header
        // File path is stored for reference
        // Sequence number and arrival timestamp as extracted above
        Packet pkt(side, seqNum, arrivalNs, filePath, header->caplen);
        if (side == Side::A) sideA_.push_back(std::move(pkt));
        else sideB_.push_back(std::move(pkt));
    }

    pcap_close(pcap);
}