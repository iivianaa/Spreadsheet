#pragma once

#include <string>
#include <vector>
#include "Table.hpp"

class CommandHandler
{
public:
    void run();

private:
    Table table;
    bool isRunning = true;
    bool isFileOpen = false;

    bool validateArgumentCount(const std::vector<std::string> &elements, size_t size);
    std::vector<std::string> split(const std::string &line);
    void handleCommand(const std::vector<std::string> &elements);
    bool isAddressValid(const std::string &address) const;
    bool areAllDigits(const std::string &address, size_t start, size_t end) const;
    void getValue(std::string &result, const std::vector<std::string> &elements);
    void parseCellAddress(const std::string &address, size_t &row, size_t &col) const;
    void parseToNumber(const std::string &address, size_t begin, size_t end, size_t &toParse) const;
};