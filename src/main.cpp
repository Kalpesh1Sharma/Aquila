#include "StreamingServer.hpp"
#include <signal.h>
#include <iostream>

StreamingServer* server_ptr = nullptr;

void signalHandler(int) {
    if (server_ptr)
        server_ptr->stop();
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Usage: ./streamer_server tcp|udp\n";
        return 1;
    }

    Mode mode = (std::string(argv[1]) == "udp") ? Mode::UDP : Mode::TCP;

    StreamingServer server(9000, mode);
    server_ptr = &server;

    signal(SIGINT, signalHandler);

    server.start();
    pause();

    return 0;
}
