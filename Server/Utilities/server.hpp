#ifndef SERVER_HPP
#define SERVER_HPP

#include "session_manager.hpp"
#include "database.hpp"

class server {
public:
    explicit server(int port);

    void start();

    void stop();

private:
    int port_;
    int listen_socket_;
    session_manager session_mgr_;
    database db_;

    int accept_new_connection();

    void handle_client_activity(int client_fd);
};

#endif // SERVER_HPP
