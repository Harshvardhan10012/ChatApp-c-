// client.cpp
#define ASIO_STANDALONE
#define _WEBSOCKETPP_CPP11_TYPE_TRAITS_
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>
#include <asio.hpp>

#include <websocketpp/config/asio_no_tls_client.hpp>
#include <websocketpp/client.hpp>

#include <iostream>
#include <thread>
#include <atomic>
#include <string>

typedef websocketpp::client<websocketpp::config::asio_client> client;
using websocketpp::connection_hdl;

int main(int argc, char* argv[]) {
    std::string uri = "ws://localhost:9002";
    if (argc > 1) uri = argv[1];

    client c;
    c.init_asio();

    std::atomic<bool> connected(false);
    connection_hdl hdl;

    c.set_open_handler([&](connection_hdl h) {
        connected = true;
        hdl = h;
        std::cout << "[Connected to server]\n";
    });

    c.set_close_handler([&](connection_hdl) {
        connected = false;
        std::cout << "[Disconnected]\n";
    });

    c.set_fail_handler([&](connection_hdl) {
        connected = false;
        std::cout << "[Connection failed]\n";
    });

    c.set_message_handler([&](connection_hdl, client::message_ptr msg) {
        std::cout << msg->get_payload() << std::endl;
    });

    websocketpp::lib::error_code ec;
    auto con = c.get_connection(uri, ec);
    if (ec) {
        std::cout << "Connect failed: " << ec.message() << std::endl;
        return 1;
    }

    c.connect(con);

    // Run ASIO event loop in background thread
    std::thread asio_thread([&]() { c.run(); });

    std::string username;
    std::cout << "Enter username: ";
    std::getline(std::cin, username);
    if (username.empty()) username = "guest";

    std::string line;
    while (true) {
        if (!std::getline(std::cin, line)) break;
        if (line == "/quit" || line == "/exit") break;
        if (!connected) {
            std::cerr << "Not connected, exiting...\n";
            break;
        }
        std::string msg = username + ": " + line;
        websocketpp::lib::error_code send_ec;
        c.send(hdl, msg, websocketpp::frame::opcode::text, send_ec);
        if (send_ec) {
            std::cerr << "Send failed: " << send_ec.message() << std::endl;
        }
    }

    // Close gracefully
    websocketpp::lib::error_code close_ec;
    c.close(hdl, websocketpp::close::status::going_away, "Client exit", close_ec);
    if (close_ec) {
        std::cerr << "Close failed: " << close_ec.message() << std::endl;
    }

    if (asio_thread.joinable()) asio_thread.join();
    return 0;
}
