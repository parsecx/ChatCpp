#include "message.hpp"
#include <sqlite3.h>
#include <sstream>
#include <iomanip>
#include <nlohmann/json.hpp>

message message::from_row(sqlite3_stmt* stmt) {
    message msg;
    msg.id = sqlite3_column_int(stmt, 0);
    msg.sender_id = sqlite3_column_int(stmt, 1);
    msg.receiver_id = sqlite3_column_int(stmt, 2);
    msg.message_text = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
    msg.timestamp = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
    return msg;
}

std::string message::insert_sql() const {
    std::ostringstream ss;
    ss << "INSERT INTO messages (sender_id, receiver_id, message_text, timestamp) VALUES ("
       << sender_id << ", "
       << receiver_id << ", "
       << "'" << message_text << "', "
       << "'" << timestamp << "');";
    return ss.str();
}

std::string message::to_json() const {
    nlohmann::json j = {
        {"id", id},
        {"sender_id", sender_id},
        {"receiver_id", receiver_id},
        {"message_text", message_text},
        {"timestamp", timestamp}
    };
    return j.dump();
}
