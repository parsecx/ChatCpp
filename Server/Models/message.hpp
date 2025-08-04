#ifndef MESSAGE_HPP
#define MESSAGE_HPP
#include <sqlite3.h>
#include <string>

class message {
public:
    int id;
    int sender_id;
    int receiver_id;
    std::string message_text;
    std::string timestamp;

    static message from_row(sqlite3_stmt* stmt);

    std::string insert_sql() const;

    std::string to_json() const;

};
#endif // USER_HPP