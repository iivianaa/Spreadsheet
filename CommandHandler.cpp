#include <iostream>
#include <sstream>
#include "CommandHandler.hpp"
#include "Messages.hpp"
#include "Table.hpp"

void CommandHandler::run()
{
    std::string line;
    std::cout << "> ";

    while (isRunning && std::getline(std::cin, line))
    {
        std::vector<std::string> commandElements = split(line);

        handleCommand(commandElements);

        std::cout << "> ";
    }
}

bool CommandHandler::validateArgumentCount(const std::vector<std::string> &elements, size_t size)
{
    if (elements.size() != size)
    {
        printNotEnoughArgumentsError();
        return false;
    }

    return true;
}

std::vector<std::string> CommandHandler::split(const std::string &line)
{
    std::istringstream fullLine(line);
    std::string currentWord;
    std::vector<std::string> splitedFullLine;

    while (fullLine >> currentWord)
    {
        splitedFullLine.push_back(currentWord);
    }

    return splitedFullLine;
}

bool CommandHandler::areAllDigits(const std::string &address, size_t start, size_t end) const
{
    for (size_t i = start; i < end; i++)
    {
        if (!std::isdigit(address[i]))
            return false;
    }

    return true;
}

bool CommandHandler::isAddressValid(const std::string &address) const
{
    if (address.empty() || address[0] != 'R')
        return false;

    size_t cPosition = address.find('C');

    if (cPosition == std::string::npos || cPosition == 1 || cPosition == address.size() - 1)
        return false;

    return areAllDigits(address, 1, cPosition) &&
           areAllDigits(address, cPosition + 1, address.size());
}

void CommandHandler::getValue(std::string &result, const std::vector<std::string> &elements)
{
    result = "";

    for (size_t i = 2; i < elements.size(); i++)
    {
        if (i > 2)
            result += " ";

        result += elements[i];
    }
}

void CommandHandler::parseToNumber(const std::string &address, size_t begin, size_t end, size_t &toParse) const
{
    for (size_t i = begin; i < end; i++)
    {
        toParse = toParse * 10 + (address[i] - '0');
    }
}

void CommandHandler::parseCellAddress(const std::string &address, size_t &row, size_t &col) const
{
    row = 0;
    col = 0;

    size_t cPosition = address.find('C');

    parseToNumber(address, 1, cPosition, row);
    parseToNumber(address, cPosition + 1, address.size(), col);
}

void CommandHandler::handleCommand(const std::vector<std::string> &elements)
{
    if (elements.empty())
        return;

    if (elements[0] == "open")
    {
        if (!validateArgumentCount(elements, 2))
            return;

        table.open(elements[1]);
        printOpenFileSuccess(table.getFileName());
        isFileOpen = true;
    }
    else if (elements[0] == "close")
    {
        if (!validateArgumentCount(elements, 1))
            return;

        if (!isFileOpen)
        {
            printFileNotOpen();
            return;
        }

        std::string fileName = table.getFileName();
        table.close();
        printCloseFileSuccess(fileName);
        isFileOpen = false;
    }
    else if (elements[0] == "save")
    {
        if (!validateArgumentCount(elements, 1))
            return;

        if (!isFileOpen)
        {
            printFileNotOpen();
            return;
        }

        table.save();
        printSaveFileSuccess(table.getFileName());
    }
    else if (elements[0] == "saveas")
    {
        if (!validateArgumentCount(elements, 2))
            return;

        if (!isFileOpen)
        {
            printFileNotOpen();
            return;
        }

        table.saveAs(elements[1]);
        printSaveFileSuccess(table.getFileName());
    }
    else if (elements[0] == "help")
    {
        if (!validateArgumentCount(elements, 1))
            return;

        printHelp();
    }
    else if (elements[0] == "exit")
    {
        if (!validateArgumentCount(elements, 1))
            return;

        isRunning = false;
        isFileOpen = false;
        printExitMessage();
    }
    else if (elements[0] == "print")
    {
        if (!validateArgumentCount(elements, 1))
            return;

        if (!isFileOpen)
        {
            printFileNotOpen();
            return;
        }

        table.print();
    }
    else if (elements[0] == "edit")
    {
        if (elements.size() < 3)
        {
            printInvalidCommandError();
            return;
        }

        if (!isFileOpen)
        {
            printFileNotOpen();
            return;
        }

        std::string address = elements[1];

        if (!isAddressValid(address))
        {
            printInvalidAddress();
            return;
        }

        std::string value;
        getValue(value, elements);

        size_t row;
        size_t col;

        parseCellAddress(address, row, col);

        if (row == 0 || col == 0)
        {
            printInvalidAddress();
            return;
        }

        row--;
        col--;

        table.edit(row, col, value);
    }
    else
    {
        printInvalidCommandError();
    }
}