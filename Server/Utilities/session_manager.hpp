#ifndef SESSION_MANAGER_HPP
#define SESSION_MANAGER_HPP

#include <unordered_map>
#include <vector>
#include <memory>
#include "session.hpp"

class session_manager {
public:
    void add_session(int socket_fd, std::shared_ptr<session> sess);
    void remove_session(int socket_fd);
    std::shared_ptr<session> get_session(int socket_fd);
    std::vector<std::shared_ptr<session>> get_all_sessions();
    std::shared_ptr<session> get_session_by_user_id(int user_id);


private:
    std::unordered_map<int, std::shared_ptr<session>> sessions_;
};

#endif // SESSION_MANAGER_HPP
