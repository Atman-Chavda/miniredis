
#include "command_handler.hpp"

#include <algorithm>
#include <cctype>

CommandHandler::CommandHandler(Database& database)
    : database_(database)
{
}

std::string CommandHandler::execute(
    const std::vector<std::string>& arguments)
{
    if (arguments.empty())
    {
        return "-ERR empty command\r\n";
    }

    std::string command = arguments[0];

    // Redis commands are case-insensitive.
    std::ranges::transform(
        command,
        command.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(std::toupper(c));
        }
    );

    if (command == "PING")
    {
        return execute_ping(arguments);
    }

    if (command == "SET")
    {
        return execute_set(arguments);
    }

    if(command == "GET")
    {
        return execute_get(arguments);
    }

    return "-ERR unknown command\r\n";
}

std::string CommandHandler::execute_ping(
    const std::vector<std::string>& arguments)
{
    if (arguments.size() != 1)
    {
        return "-ERR wrong number of arguments for 'ping' command\r\n";
    }

    return "+PONG\r\n";
}

std::string CommandHandler::execute_set(
    const std::vector<std::string>& arguments)
{
    if (arguments.size() != 3)
    {
        return "-ERR wrong number of arguments for 'set' command\r\n";
    }

    database_.set(arguments[1], arguments[2]);

    return "+OK\r\n";
}

std::string CommandHandler::execute_get(const std::vector<std::string> &arguments)
{
    if (arguments.size() != 2)
    {
        return "-ERR wrong number of arguments for 'get' command\r\n";
    }

    std::string value;

    if (!database_.get(arguments[1], value))
    {
        return "$-1\r\n";
    }

    return "$" + std::to_string(value.size()) + "\r\n" + value + "\r\n";
}
