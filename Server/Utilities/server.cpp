#include "server.hpp"
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <cstring>
#include <iostream>
#include "command_parser.hpp"

server::server(int port)
    : port_(port), listen_socket_(-1), db_("chat.db") {
}

void server::start() {
    listen_socket_ = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket_ < 0) {
        std::cerr << "[server] Failed to create socket\n";
        return;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port_);

    int opt = 1;
    setsockopt(listen_socket_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if (bind(listen_socket_, (sockaddr *) &addr, sizeof(addr)) < 0) {
        std::cerr << "[server] Bind failed\n";
        return;
    }

    if (listen(listen_socket_, SOMAXCONN) < 0) {
        std::cerr << "[server] Listen failed\n";
        return;
    }

    std::cout << "[server] Listening on port " << port_ << std::endl;

    fd_set master_set, read_fds;
    FD_ZERO(&master_set);
    FD_SET(listen_socket_, &master_set);
    int fd_max = listen_socket_;

    while (true) {
        read_fds = master_set;
        if (select(fd_max + 1, &read_fds, nullptr, nullptr, nullptr) < 0) {
            std::cerr << "[server] select() failed\n";
            break;
        }

        for (int fd = 0; fd <= fd_max; ++fd) {
            if (FD_ISSET(fd, &read_fds)) {
                if (fd == listen_socket_) {
                    int new_fd = accept_new_connection();
                    if (new_fd >= 0) {
                        FD_SET(new_fd, &master_set);
                        if (new_fd > fd_max) fd_max = new_fd;
                    }
                } else {
                    handle_client_activity(fd);
                }
            }
        }
    }
}

void server::stop() {
    if (listen_socket_ != -1) {
        close(listen_socket_);
        listen_socket_ = -1;
    }
}

int server::accept_new_connection() {
    sockaddr_in client_addr{};
    socklen_t addr_len = sizeof(client_addr);
    int client_socket = accept(listen_socket_, (sockaddr *) &client_addr, &addr_len);
    if (client_socket >= 0) {
        std::cout << "[server] New connection accepted: socket " << client_socket << std::endl;
        auto sess = std::make_shared<session>(client_socket);
        session_mgr_.add_session(client_socket, sess);
    }
    return client_socket;
}


void server::handle_client_activity(int client_fd) {
    auto sess = session_mgr_.get_session(client_fd);
    if (!sess) {
        std::cerr << "[server] No session found for fd " << client_fd << std::endl;
        return;
    }

    sess->read();

    if (sess->buffer.empty()) {
        std::cout << "[server] Client disconnected: fd " << client_fd << std::endl;
        session_mgr_.remove_session(client_fd);
        close(client_fd);
        return;
    }

    std::cout << "[server] Received command from fd " << client_fd << ": " << sess->buffer;

    auto tokens = command_parser::split(sess->buffer);
    sess->buffer.clear();

    if (tokens.empty()) {
        sess->write("ERR empty command\n");
        return;
    }

    const std::string &command = tokens[0];

    if (command == "AUTH") {
        if (tokens.size() != 3) {
            sess->write("ERR usage: AUTH <username> <password>\n");
            return;
        }

        std::cout << "[server] AUTH requested: " << tokens[1] << std::endl;

        auto user_opt = db_.get_user_by_name(tokens[1]);
        if (!user_opt.has_value()) {
            sess->write("ERR unknown user\n");
            return;
        }

        if (!user_opt->check_password(tokens[2])) {
            sess->write("ERR wrong password\n");
            return;
        }

        sess->user_id = user_opt->id;
        sess->authenticated = true;

        std::cout << "[server] AUTH success: user_id = " << sess->user_id << std::endl;
        sess->write("OK authenticated\n");
        return;
    }

    if (command == "SEND") {
        if (!sess->authenticated) {
            sess->write("ERR not authenticated\n");
            return;
        }

        if (tokens.size() < 3) {
            sess->write("ERR usage: SEND <receiver_id> <message>\n");
            return;
        }

        int receiver_id = std::stoi(tokens[1]);
        std::string message_text;
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (i > 2) message_text += " ";
            message_text += tokens[i];
        }

        message msg;
        msg.sender_id = sess->user_id;
        msg.receiver_id = receiver_id;
        msg.message_text = message_text;
        msg.timestamp = "now";

        db_.insert_message(msg);

        std::cout << "[server] SEND: from " << sess->user_id << " to " << receiver_id
                << " msg: " << message_text << std::endl;

        auto target_session = session_mgr_.get_session(receiver_id);
        if (target_session) {
            std::cout << "[server] Forwarding message to session with fd " << target_session->socket_fd << std::endl;
            target_session->write("FROM " + std::to_string(sess->user_id) + ": " + message_text + "\n");
        } else {
            std::cout << "[server] No active session for receiver_id " << receiver_id << std::endl;
        }

        sess->write("OK message sent\n");
        return;
    }

    sess->write("ERR unknown command\n");
}
