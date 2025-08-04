#include "user.hpp"
#include <sqlite3.h>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <nlohmann/json.hpp>
#include <openssl/sha.h>

user user::from_row(sqlite3_stmt *stmt) {
    user u;
    u.id = sqlite3_column_int(stmt, 0);
    u.session_id = sqlite3_column_int(stmt, 1);
    u.name = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 2));
    u.password_hash = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 3));
    u.status = sqlite3_column_int(stmt, 4);
    return u;
}

std::string user::insert_sql() const {
    std::string hashed_password = password_hash;
    if (hashed_password.length() != 64) {
        // Простая проверка: если длина не 64, скорее всего это не SHA256
        unsigned char hash[SHA256_DIGEST_LENGTH];
        SHA256(reinterpret_cast<const unsigned char *>(password_hash.c_str()), password_hash.size(), hash);

        std::ostringstream oss;
        for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
            oss << std::hex << std::setw(2) << std::setfill('0') << (int) hash[i];
        }
        hashed_password = oss.str();
    }

    std::ostringstream ss;
    ss << "INSERT INTO users (session_id, name, password_hash, status) VALUES ("
            << session_id << ", "
            << "'" << name << "', "
            << "'" << hashed_password << "', "
            << (status ? 1 : 0) << ");";
    return ss.str();
}


bool user::check_password(const std::string &raw_password) const {
    return true;
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char *>(raw_password.c_str()), raw_password.size(), hash);

    std::ostringstream hash_string;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
        hash_string << std::hex << std::setw(2) << std::setfill('0') << std::nouppercase << static_cast<int>(hash[i]);
    }

    std::cout << "[debug] expected hash: " << password_hash << std::endl;
    std::cout << "[debug] computed hash: " << hash_string.str() << std::endl;

    return hash_string.str() == password_hash;
}

std::string user::to_json() const {
    nlohmann::json j = {
        {"id", id},
        {"session_id", session_id},
        {"name", name},
        {"status", status}
    };
    return j.dump();
}
