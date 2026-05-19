#pragma once

#include <string>
#include <vector>
#include "Cell.hpp"

class Table
{
public:
    Table();

    // for files
    void open(const std::string &fileNAme);
    void close();
    void save() const;
    void saveAs(const std::string &fileName);

    // for cells
    void setCell(size_t row, size_t col, const std::string &value);
    std::string getCell(size_t row, size_t col) const;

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
};