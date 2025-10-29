// server.cpp
#define ASIO_STANDALONE
#define _WEBSOCKETPP_CPP11_TYPE_TRAITS_
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>
#include <asio.hpp>


#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

#include <iostream>
#include <set>
#include <mutex>
#include <string>

typedef websocketpp::server<websocketpp::config::asio> server;
using websocketpp::connection_hdl;

class ChatServer {
public:
    ChatServer() {
        m_server.init_asio();

        m_server.set_open_handler([this](connection_hdl hdl) {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_connections.insert(hdl);
            std::cout << "[+] Client connected. Total: " << m_connections.size() << std::endl;
        });

        m_server.set_close_handler([this](connection_hdl hdl) {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_connections.erase(hdl);
            std::cout << "[-] Client disconnected. Total: " << m_connections.size() << std::endl;
        });

        m_server.set_message_handler([this](connection_hdl, server::message_ptr msg) {
            std::string payload = msg->get_payload();
            std::cout << "[<] Received: " << payload << std::endl;
            broadcast(payload);
        });
    }

    void run(uint16_t port) {
        m_server.listen(port);
        m_server.start_accept();
        std::cout << "Server listening on port " << port << std::endl;
        try {
            m_server.run();
        } catch (const std::exception &e) {
            std::cerr << "Server exception: " << e.what() << std::endl;
        }
    }

private:
    void broadcast(const std::string &message) {
        std::lock_guard<std::mutex> lock(m_mutex);
        for (auto it = m_connections.begin(); it != m_connections.end();) {
            connection_hdl hdl = *it;
            websocketpp::lib::error_code ec;
            m_server.send(hdl, message, websocketpp::frame::opcode::text, ec);
            if (ec) {
                // if send fails remove connection
                it = m_connections.erase(it);
            } else {
                ++it;
            }
        }
    }

    server m_server;
    std::set<connection_hdl, std::owner_less<connection_hdl>> m_connections;
    std::mutex m_mutex;
};

int main(int argc, char* argv[]) {
    uint16_t port = 9002;
    if (argc > 1) port = static_cast<uint16_t>(std::stoi(argv[1]));

    ChatServer s;
    s.run(port);
    return 0;
}
