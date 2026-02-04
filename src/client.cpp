#include "Packet.hpp"
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <chrono>
#include <cstring>

using Clock = std::chrono::steady_clock;

uint64_t nowMicros() {
    return std::chrono::duration_cast<std::chrono::microseconds>(
        Clock::now().time_since_epoch()).count();
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cout << "Usage: ./client tcp|udp <server_ip>\n";
        return 1;
    }

    bool use_udp = (std::string(argv[1]) == "udp");
    const char* server_ip = argv[2];
    int port = 9000;

    int sock = socket(AF_INET, use_udp ? SOCK_DGRAM : SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    inet_pton(AF_INET, server_ip, &server.sin_addr);

    if (!use_udp) {
        if (connect(sock, (sockaddr*)&server, sizeof(server)) < 0) {
            perror("connect");
            return 1;
        }
    } else {
        // UDP handshake packet
        sendto(sock, "H", 1, 0,
               (sockaddr*)&server, sizeof(server));
    }

    uint32_t last_seq = 0;
    bool first = true;
    uint64_t lost_packets = 0;
    uint64_t received_packets = 0;

    auto start_time = Clock::now();

    while (true) {
        Packet pkt{};
        ssize_t bytes = recv(sock, &pkt, sizeof(pkt), 0);
        if (bytes <= 0)
            break;

        uint64_t now = nowMicros();
        double latency_ms = (now - pkt.timestamp_us) / 1000.0;

        if (!first) {
            if (pkt.sequence_number > last_seq + 1) {
                lost_packets += pkt.sequence_number - (last_seq + 1);
            }
        }

        last_seq = pkt.sequence_number;
        first = false;
        received_packets++;

        auto elapsed =
            std::chrono::duration_cast<std::chrono::seconds>(
                Clock::now() - start_time).count();

        double fps = (elapsed > 0)
                         ? received_packets / (double)elapsed
                         : 0.0;

        std::cout
            << "SEQ=" << pkt.sequence_number
            << "  LATENCY=" << latency_ms << " ms"
            << "  LOST=" << lost_packets
            << "  FPS=" << fps
            << "  PAYLOAD=" << pkt.payload
            << std::endl;
    }

    close(sock);
    return 0;
}
