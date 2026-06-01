#pragma once

#include <string>
#include <vector>
#include "Cell.hpp"

class Table
{
public:
    Table();

    // for files
    void open(const std::string &fileName);
    void close();
    void save() const;
    void saveAs(const std::string &newFileName);
    void print() const;
    void edit(size_t row, size_t col, const std::string &value);

    // for cells
    void setCell(size_t row, size_t col, const std::string &value);
    std::string getCell(size_t row, size_t col) const;
    size_t getRows() const;
    size_t getCols() const;

    // states
    bool isOpen() const;
    std::string getFileName() const;

private:
    std::vector<std::vector<Cell>> data;

    std::string fileName;
    bool opened;

    size_t rows;
    size_t cols;

    void clear();
    void resize(size_t newRows, size_t newCols);
    void createFile();
    void findMaxColWidths(std::vector<size_t> &colWidths) const;
    std::string trim(const std::string &value);
    void readFromFile(std::ifstream &file, size_t &maxCols);
    double getNumericValue(size_t row, size_t col) const;
    double evaluateFormula(const std::string &formula) const;
    double toNumber(const std::string &token) const;
    double getValueFromToken(const std::string &token) const;
    std::string getDisplayValue(size_t row, size_t col) const;
    void test();
};