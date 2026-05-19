#pragma once
#include <string>

void printNotEnoughArgumentsError();
void printInvalidCommandError();

void printOpenFileSuccess(const std::string& fileName);
void printCloseFileSuccess(const std::string& fileName);
void printSaveFileSuccess(const std::string& fileName);

void printHelp();
void printExitMessage();