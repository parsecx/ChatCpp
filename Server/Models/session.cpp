#include "session.hpp"
#include <unistd.h>
#include <sys/socket.h>
#include <cstring>

session::session(int socket_fd)
    : socket_fd(socket_fd), user_id(-1), authenticated(false) {}

void session::read() {
    char buf[1024];
    ssize_t bytes_read = recv(socket_fd, buf, sizeof(buf), 0);
    if (bytes_read > 0) {
        buffer.append(buf, bytes_read);
    }
}

void session::write(const std::string& data) const {
    send(socket_fd, data.c_str(), data.size(), 0);
}

void session::close() const {
    ::close(socket_fd);
}
