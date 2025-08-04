cmake_minimum_required(VERSION 3.16)
project(Server)

set(CMAKE_CXX_STANDARD 23)

include_directories(/opt/homebrew/opt/sqlite/include)
link_directories(/opt/homebrew/opt/sqlite/lib)

include_directories(
        ${CMAKE_CURRENT_SOURCE_DIR}/Models
        ${CMAKE_CURRENT_SOURCE_DIR}/Utilities
)

add_executable(Server
        main.cpp
        Models/user.cpp
        Models/message.cpp
        Models/session.cpp
        Utilities/database.cpp
        Utilities/command_parser.cpp
        Utilities/session_manager.cpp
        Utilities/server.cpp
        Utilities/chat_client.cpp
)


target_link_libraries(Server PRIVATE sqlite3)
find_package(nlohmann_json CONFIG REQUIRED)
target_link_libraries(Server PRIVATE nlohmann_json::nlohmann_json)
find_package(OpenSSL REQUIRED)
target_link_libraries(Server PRIVATE OpenSSL::Crypto)


