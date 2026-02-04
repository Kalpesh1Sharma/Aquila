#ifndef STREAMING_SERVER_HPP
#define STREAMING_SERVER_HPP

#include <atomic>
#include <thread>
#include <vector>
#include <mutex>
#include <netinet/in.h>

enum class Mode {
    TCP,
    UDP
};

class StreamingServer {
public:
    StreamingServer(int port, Mode mode);
    ~StreamingServer();

    void start();
    void stop();

private:
    int server_fd;
    int port;
    Mode mode;
    std::atomic<bool> is_running;

    std::thread accept_thread;
    std::vector<std::thread> client_threads;
    std::mutex client_mutex;

    sockaddr_in udp_client_addr{};
    bool udp_client_known = false;

    void acceptConnections();
    void handleTcpClient(int client_fd);
    void udpStreamLoop();

    bool sendAll(int sock, const char* data, size_t length);
};

#endif
