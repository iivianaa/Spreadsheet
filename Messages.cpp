#include <iostream>
#include <string>
#include "Messages.hpp"

static const char *HELP_SUBMESSAGE = "Try again or type 'help' to see all valid commands!";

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
              << "exit - exits the program\n"
              << "print - prints the table\n"
              << "edit R<M>C<N> value - replace row M col N with value\n";
}

void printExitMessage()
{
    std::cout << "Exiting the program...\n";
}

void printInvalidAddress()
{
    std::cout << "Invalid cell address!\n";
}

void printErrorSavingFile()
{
    std::cout << "Error saving file!\n";
}

void printErrorReadingCell(size_t row, size_t col, const std::string &data)
{
    std::cout << "Error: row " << row << " col " << col << ", " << data << " is unknown data type!\n";
}

void printInvalidValue(const std::string &value)
{
    std::cout << "The value " << value << " is invalid!\n";
}

void printFileNotOpen()
{
    std::cout << "File must be open to execute this command!\n";
}