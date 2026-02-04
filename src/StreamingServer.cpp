#include "StreamingServer.hpp"
#include "Packet.hpp"
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>
#include <iostream>
#include <cstring>
#include <chrono>

using Clock = std::chrono::steady_clock;

StreamingServer::StreamingServer(int port, Mode mode)
    : port(port), mode(mode), is_running(false), server_fd(-1) {}

StreamingServer::~StreamingServer() {
    stop();
}

void StreamingServer::start() {
    signal(SIGPIPE, SIG_IGN);

    server_fd = socket(AF_INET,
                       mode == Mode::TCP ? SOCK_STREAM : SOCK_DGRAM,
                       0);

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));

    is_running = true;

    if (mode == Mode::TCP) {
        listen(server_fd, 5);
        accept_thread = std::thread(&StreamingServer::acceptConnections, this);
        std::cout << "TCP server started on port " << port << std::endl;
    } else {
        std::thread(&StreamingServer::udpStreamLoop, this).detach();
        std::cout << "UDP server started on port " << port << std::endl;
    }
}

void StreamingServer::stop() {
    if (!is_running) return;

    is_running = false;

    if (server_fd >= 0) {
        close(server_fd);
        server_fd = -1;
    }

    if (accept_thread.joinable())
        accept_thread.join();

    std::lock_guard<std::mutex> lock(client_mutex);
    for (auto &t : client_threads)
        if (t.joinable())
            t.join();

    client_threads.clear();

    std::cout << "Server stopped cleanly" << std::endl;
}

void StreamingServer::acceptConnections() {
    while (is_running) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) break;

        std::lock_guard<std::mutex> lock(client_mutex);
        client_threads.emplace_back(
            &StreamingServer::handleTcpClient, this, client_fd
        );
    }
}

bool StreamingServer::sendAll(int sock, const char* data, size_t length) {
    size_t sent = 0;
    while (sent < length) {
        ssize_t s = send(sock, data + sent, length - sent, 0);
        if (s <= 0) return false;
        sent += s;
    }
    return true;
}

void StreamingServer::handleTcpClient(int client_fd) {
    uint32_t seq = 0;

    while (is_running) {
        Packet pkt{};
        pkt.sequence_number = seq++;
        pkt.timestamp_us =
            std::chrono::duration_cast<std::chrono::microseconds>(
                Clock::now().time_since_epoch()).count();

        snprintf(pkt.payload, PAYLOAD_SIZE, "TCP_FRAME_%u", pkt.sequence_number);

        if (!sendAll(client_fd, (char*)&pkt, sizeof(pkt)))
            break;

        usleep(33000);
    }

    close(client_fd);
}

void StreamingServer::udpStreamLoop() {
    char dummy[1];
    socklen_t len = sizeof(udp_client_addr);

    recvfrom(server_fd, dummy, sizeof(dummy), 0,
             (sockaddr*)&udp_client_addr, &len);

    udp_client_known = true;

    uint32_t seq = 0;

    while (is_running && udp_client_known) {
        Packet pkt{};
        pkt.sequence_number = seq++;
        pkt.timestamp_us =
            std::chrono::duration_cast<std::chrono::microseconds>(
                Clock::now().time_since_epoch()).count();

        snprintf(pkt.payload, PAYLOAD_SIZE, "UDP_FRAME_%u", pkt.sequence_number);

        sendto(server_fd, &pkt, sizeof(pkt), 0,
               (sockaddr*)&udp_client_addr, sizeof(udp_client_addr));

        usleep(33000);
    }
}
