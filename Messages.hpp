#pragma once
#include <string>

void printNotEnoughArgumentsError();
void printInvalidCommandError();

void printOpenFileSuccess(const std::string &fileName);
void printCloseFileSuccess(const std::string &fileName);
void printSaveFileSuccess(const std::string &fileName);

void printHelp();
void printExitMessage();
void printErrorSavingFile();

void printInvalidAddress();
void printErrorReadingCell(size_t row, size_t col,const std::string &data);
void printInvalidValue(const std::string &value);
void printFileNotOpen();