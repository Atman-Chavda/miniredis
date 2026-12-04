#pragma once

#include "../storage/database.hpp"

#include <string>
#include <vector>

class CommandHandler
{
public:
    explicit CommandHandler(Database& database);

    [[nodiscard]]
    std::string execute(const std::vector<std::string>& arguments);

private:
    [[nodiscard]]
    std::string execute_ping(const std::vector<std::string>& arguments);

    [[nodiscard]]
    std::string execute_set(const std::vector<std::string>& arguments);

    [[nodiscard]]
    std::string execute_get(const std::vector<std::string>& arguments);

    [[nodiscard]]
    std::string execute_del(const std::vector<std::string>& arguments);
    
    [[nodiscard]]
    std::string execute_exists(const std::vector<std::string>& arguments);

    Database& database_;
};