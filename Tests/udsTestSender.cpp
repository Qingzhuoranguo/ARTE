#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/un.h>

#include <cstring>

int main () {
    std::cout << "Starting UDS Test Sender..." << std::endl;

    // Create a Unix domain socket
    int fd = socket (AF_UNIX, SOCK_DGRAM, 0);
    if (fd == -1) {
        std::cerr << "Failed to create socket" << std::endl;
        return 1;
    }

    // 2. set receiver address
    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, "/tmp/uds_socket");

    // 3. send message to receiver
    static int count = 0;
    std::string msg = "UDS msg, count: " + std::to_string(count ++);

    int sent = sendto (
        fd,
        msg.c_str(),
        msg.size(),
        0,
        (sockaddr*)&addr,
        sizeof(addr)
    );
    if (sent == -1) {
        std::cerr << "Failed to send message" << std::endl;
        return 1;
    }


    return 0;
}