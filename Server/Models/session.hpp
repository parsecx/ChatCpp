#ifndef SESSION_HPP
#define SESSION_HPP

#include <string>

class session {
public:
    int socket_fd;
    int user_id;
    std::string user_name;
    bool authenticated;
    std::string buffer;

    explicit session(int socket_fd);

    void read();
    void write(const std::string& data) const;
    void close() const;
};

#endif // SESSION_HPP
