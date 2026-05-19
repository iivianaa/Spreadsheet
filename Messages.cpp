#include "Messages.hpp"
#include <iostream>
#include <string>

static const char* HELP_SUBMESSAGE = "Try again or type 'help' to see all valid commands!";

void printNotEnoughArgumentsError()
{
    std::cout << "Invalid number of arguments! " << HELP_SUBMESSAGE << "\n";
}

void printInvalidCommandError()
{
    std::cout << "Invalid command! " << HELP_SUBMESSAGE << "\n";
}

void printOpenFileSuccess(const std::string &fileName)
{
    std::cout << "Successfully opened " << fileName << "\n";
}

void printCloseFileSuccess(const std::string &fileName)
{
    std::cout << "Successfully closed " << fileName << "\n";
}

void printSaveFileSuccess(const std::string &fileName)
{
    std::cout << "Successfully saved " << fileName << "\n";
}

void printHelp()
{
    std::cout << "The following commands are supported:\n"
              << "open <file> - opens <file>\n"
              << "close - closes currently opened file\n"
              << "save - save the currently open file\n"
              << "saveas <file> - saves the currenty open file in <file>\n"
              << "help - prints this information\n"
              << "exit - exits the program\n";
}

void printExitMessage()
{
    std::cout << "Exiting the program...\n";
}