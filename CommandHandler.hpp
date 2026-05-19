#pragma once

#include <string>
#include <vector>

class CommandHandler
{
    public:
    void run();

    private:
    bool validateArgumentCount(const std::vector<std::string>& elements, size_t size);
    std::vector<std::string> split(const std::string& line);
    void handleCommand(const std::vector<std::string>& elements);
};