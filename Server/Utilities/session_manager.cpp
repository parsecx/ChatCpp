#include "session_manager.hpp"
#include "session.hpp"

void session_manager::add_session(int socket_fd, std::shared_ptr<session> sess) {
    sessions_[socket_fd] = std::move(sess);
}

void session_manager::remove_session(int socket_fd) {
    sessions_.erase(socket_fd);
}

std::shared_ptr<session> session_manager::get_session_by_user_id(int user_id) {
    for (const auto &[fd, sess]: sessions_) {
        if (sess && sess->authenticated && sess->user_id == user_id) {
            return sess;
        }
    }
    return nullptr;
}


std::shared_ptr<session> session_manager::get_session(int socket_fd) {
    auto it = sessions_.find(socket_fd);
    if (it != sessions_.end()) {
        return it->second;
    }
    return nullptr;
}

std::vector<std::shared_ptr<session> > session_manager::get_all_sessions() {
    std::vector<std::shared_ptr<session> > result;
    for (const auto &[fd, sess]: sessions_) {
        result.push_back(sess);
    }
    return result;
}
