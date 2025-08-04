#ifndef CHAT_CLIENT_HPP
#define CHAT_CLIENT_HPP

#include <string>

class chat_client {
public:
    chat_client(const std::string& host, int port);
    ~chat_client();

    bool connect_to_server();
    void disconnect();

    bool send_raw(const std::string& message);
    bool send_auth(const std::string& username, const std::string& password);
    bool send_message(int receiver_id, const std::string& text);

    std::string receive(); // Блокирующее чтение (можно будет вынести в поток)
    bool is_connected() const;

private:
    int socket_fd_;
    std::string host_;
    int port_;
    bool connected_;
};

#endif // CHAT_CLIENT_HPP
