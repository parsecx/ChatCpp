#include "chat_client.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

chat_client::chat_client(const std::string& host, int port)
    : socket_fd_(-1), host_(host), port_(port), connected_(false) {}

chat_client::~chat_client() {
    disconnect();
}

bool chat_client::connect_to_server() {
    socket_fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd_ < 0) {
        return false;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port_);
    if (inet_pton(AF_INET, host_.c_str(), &server_addr.sin_addr) <= 0) {
        return false;
    }

    if (connect(socket_fd_, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        return false;
    }

    connected_ = true;
    return true;
}

void chat_client::disconnect() {
    if (connected_) {
        close(socket_fd_);
        connected_ = false;
    }
}

bool chat_client::send_raw(const std::string& message) {
    if (!connected_) return false;
    std::string msg = message + "\n";
    std::cout << "[client] sending: " << msg;
    return send(socket_fd_, msg.c_str(), msg.length(), 0) >= 0;
}

bool chat_client::send_auth(const std::string& username, const std::string& password) {
    return send_raw("AUTH " + username + " " + password);
}

bool chat_client::send_message(int receiver_id, const std::string& text) {
    return send_raw("SEND " + std::to_string(receiver_id) + " " + text);
}


std::string chat_client::receive() {
    char buffer[1024];
    ssize_t n = ::recv(socket_fd_, buffer, sizeof(buffer) - 1, 0);
    if (n <= 0) return "";
    buffer[n] = '\0';
    std::cout << "[client] received: " << buffer;
    return std::string(buffer);
}



bool chat_client::is_connected() const {
    return connected_;
}
