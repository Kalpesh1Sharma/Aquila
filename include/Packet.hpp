#ifndef PACKET_HPP
#define PACKET_HPP

#include <cstdint>
#include <cstddef>   // ✅ REQUIRED for size_t

constexpr std::size_t PAYLOAD_SIZE = 64;

struct Packet {
    uint32_t sequence_number;
    uint64_t timestamp_us;
    char payload[PAYLOAD_SIZE];
};

#endif
