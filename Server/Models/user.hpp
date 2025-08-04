#ifndef USER_HPP
#define USER_HPP
#include <sqlite3.h>
#include <string>

class user {
public:
    int id;
    int session_id;
    std::string name;
    std::string password_hash;
    bool status;

    static user from_row(sqlite3_stmt* stmt);

    std::string insert_sql() const;

    bool check_password(const std::string& rawPassword) const;

    std::string to_json() const;

};
#endif // USER_HPP
