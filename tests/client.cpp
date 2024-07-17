#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int setupClientSocket(const char* server_ip, int port) {
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd == -1) {
        std::cerr << "Failed to create socket" << std::endl;
        return -1;
    }

    sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    if (inet_pton(AF_INET, server_ip, &server_address.sin_addr) <= 0) {
        std::cerr << "Invalid address or address not supported" << std::endl;
        close(client_fd);
        return -1;
    }

    if (connect(client_fd, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        std::cerr << "Connection failed" << std::endl;
        close(client_fd);
        return -1;
    }

    return client_fd;
}

void communicate(int client_fd) {
    char buffer[1024];
    while (true) {
        std::cout << "Enter message: ";
        std::string message;
        std::getline(std::cin, message);

        if (send(client_fd, message.c_str(), message.length(), 0) == -1) {
            std::cerr << "Failed to send message" << std::endl;
            break;
        }

        int bytes_received = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received == -1) {
            std::cerr << "Failed to receive message" << std::endl;
            break;
        } else if (bytes_received == 0) {
            std::cout << "Server closed connection" << std::endl;
            break;
        }

        buffer[bytes_received] = '\0';
        std::cout << "Server: " << buffer << std::endl;
    }

    close(client_fd);
}

int main() {
    const char* server_ip = "127.0.0.1";
    int port = 8080;

    int client_fd = setupClientSocket(server_ip, port);
    if (client_fd == -1) {
        return -1;
    }

    communicate(client_fd);

    return 0;
}
