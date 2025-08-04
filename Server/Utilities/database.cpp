#include "database.hpp"
#include <iostream>

#include "message.hpp"
#include "user.hpp"


database::database(const std::string &path) : db_(nullptr) {
    if (sqlite3_open(path.c_str(), &db_) != SQLITE_OK) {
        std::cerr << "Failed to open database: " << sqlite3_errmsg(db_) << std::endl;
    } else {
        init_schema();
    }
}

database::~database() {
    if (db_) {
        sqlite3_close(db_);
    }
}

void database::init_schema() {
    const char *init_sql =
            "CREATE TABLE IF NOT EXISTS users ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "session_id INTEGER, "
            "name TEXT NOT NULL UNIQUE, "
            "password_hash TEXT NOT NULL, "
            "status INTEGER NOT NULL);"
            "CREATE TABLE IF NOT EXISTS messages ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "sender_id INTEGER NOT NULL, "
            "receiver_id INTEGER NOT NULL, "
            "message_text TEXT NOT NULL, "
            "timestamp TEXT NOT NULL);";


    execute_sql(init_sql);
}

bool database::execute_sql(const std::string &sql) {
    char *err = nullptr;
    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
        std::cerr << "SQLite error: " << err << std::endl;
        sqlite3_free(err);
        return false;
    }
    return true;
}

bool database::insert_user(const user &user) {
    std::string sql = user.insert_sql();
    std::cout << "[debug] SQL: " << sql << std::endl;

    char *errMsg = nullptr;
    int rc = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg);

    if (rc != SQLITE_OK) {
        std::cerr << "[sqlite error] " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    std::cout << "[debug] insert_user succeeded" << std::endl;
    return true;
}


bool database::insert_message(const message &m) {
    std::string sql = m.insert_sql();
    return execute_sql(sql);
}

std::optional<user> database::get_user_by_name(const std::string &name) {
    sqlite3_stmt *stmt = nullptr;
    const char *sql = "SELECT id, session_id, name, password_hash, status FROM users WHERE name = ? LIMIT 1;";

    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return std::nullopt;
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_STATIC);

    user result;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        result = user::from_row(stmt);
        sqlite3_finalize(stmt);
        return result;
    }

    sqlite3_finalize(stmt);
    return std::nullopt;
}

std::vector<message> database::get_messages_for_user(int user_id) {
    std::vector<message> messages;
    sqlite3_stmt *stmt = nullptr;

    const char *sql = "SELECT id, sender_id, receiver_id, message_text, timestamp "
            "FROM messages WHERE receiver_id = ? ORDER BY id ASC;";

    if (sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return messages;
    }

    sqlite3_bind_int(stmt, 1, user_id);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        messages.push_back(message::from_row(stmt));
    }

    sqlite3_finalize(stmt);
    return messages;
}

void database::clear_database() {
    execute_sql("DELETE FROM users;");
    execute_sql("DELETE FROM messages;");
    execute_sql("VACUUM;");
}

