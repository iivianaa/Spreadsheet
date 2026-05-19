#include "CommandHandler.hpp"
#include "Messages.hpp"
#include <iostream>
#include <sstream>

void CommandHandler::run()
{
    std::string line;
    std::cout << "> ";

    while (std::getline(std::cin, line))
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

void CommandHandler::handleCommand(const std::vector<std::string> &elements)
{
    if (elements.empty())
        return;

    if (elements[0] == "open")
    {
        if (!validateArgumentCount(elements, 2))
            return;

        // handle opening
    }
    else if (elements[0] == "close")
    {
        if (!validateArgumentCount(elements, 1))
            return;

        // handle closing
    }
    else if (elements[0] == "save")
    {
        if (!validateArgumentCount(elements, 1))
            return;

        // handle saving
    }
    else if (elements[0] == "saveas")
    {
        if (!validateArgumentCount(elements, 2))
            return;

        // handle saveas
    }
    else if (elements[0] == "help")
    {
        if (!validateArgumentCount(elements, 1))
            return;

        // handle helping
    }
    else if (elements[0] == "exit")
    {
        if (!validateArgumentCount(elements, 1))
            return;

        // handle exiting
    }
    else
    {
        printInvalidCommandError();
    }
}

/*
- to make elements[0] a const probably
*/