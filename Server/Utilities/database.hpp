#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <string>
#include <vector>
#include <optional>
#include <sqlite3.h>
#include "message.hpp"
#include "user.hpp"



class database {
public:
    explicit database(const std::string& path);
    ~database();

    bool insert_user(const user& u);
    bool insert_message(const message& m);

    std::optional<user> get_user_by_name(const std::string& name);
    std::vector<message> get_messages_for_user(int user_id);
    void clear_database();

private:
    sqlite3* db_;
    bool execute_sql(const std::string& sql);
    void init_schema();
};

#endif // DATABASE_HPP
