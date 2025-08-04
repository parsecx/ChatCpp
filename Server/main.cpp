#include "server.hpp"
#include "chat_client.hpp"
#include "database.hpp"
#include "user.hpp"
#include <thread>
#include <chrono>
#include <iostream>

void run_server() {
    server srv(5555);
    srv.start();
}

int main() {
    {
        database db("penis.db");
        user u1;
        u1.name = "ivan";
        u1.password_hash = "pass1";
        u1.session_id = 1;
        u1.status = true;
        db.insert_user(u1);

        user u2;
        u2.name = "bob";
        u2.password_hash = "pass2";
        u2.session_id = 2;
        u2.status = true;
        db.insert_user(u2);
    }

    std::thread server_thread(run_server);
    std::this_thread::sleep_for(std::chrono::seconds(1)); // подождать запуск сервера

    chat_client client1("127.0.0.1", 5555);
    chat_client client2("127.0.0.1", 5555);

    if (!client1.connect_to_server() || !client2.connect_to_server()) {
        std::cerr << "Client connection failed\n";
        return 1;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    client1.send_auth("ivan", "pass1");
    client2.send_auth("bob", "pass2");
    client1.receive();
    client2.receive();

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    client1.send_message(2, "Hi bob");

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    std::string bob_response = client2.receive();
    std::cout << "[bob] raw: " << bob_response << std::endl;
    client2.send_message(1, "Hi ivan!");

    std::string ivan_response = client1.receive();
    std::cout << "[ivan] raw: " << ivan_response << std::endl;


    client1.disconnect();
    client2.disconnect();

    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::exit(0);
}
