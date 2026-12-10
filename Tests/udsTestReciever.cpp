#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/un.h>

#include <cstring>

int main () {
    std::cout << "Starting UDS Test Receiver..." << std::endl;

    int fd = socket(AF_UNIX, SOCK_DGRAM, 0);
    if (fd == -1) {
        std::cerr << "Failed to create socket" << std::endl;
        return 1;
    }

    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, "/tmp/uds_socket");

    unlink(addr.sun_path);

    if (bind(fd, (sockaddr*)&addr, sizeof(addr)) == -1) {
        std::cerr << "Failed to bind socket" << std::endl;
        return 1;
    }

    char buffer[1024];
    while (true ){
        int received = recvfrom(fd, buffer, sizeof(buffer) - 1, 0, nullptr, nullptr);
        if (received == -1) {
            std::cerr << "Failed to receive message" << std::endl;
            return 1;
        }
        buffer[received] = '\0';
        std::cout << "Received message: " << buffer << std::endl;

    }


    return 0;
}