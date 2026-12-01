
#pragma once

#include <asio.hpp>

#include "commands/command_handler.hpp"
#include "protocol/resp_parser.hpp"

#include <array>
#include <deque>
#include <memory>
#include <string>

class ClientSession : public std::enable_shared_from_this<ClientSession>
{
public:
    ClientSession(asio::ip::tcp::socket socket, Database& database);

    void start();

private:
    void do_read();
    void process_input();

    void queue_response(std::string response);
    void do_write();

    asio::ip::tcp::socket socket_;
    std::array<char, 4096> buffer_{};

    std::string input_buffer_;
    RespParser parser_;

    CommandHandler command_handler_;
    std::deque<std::string> write_queue_;
};
