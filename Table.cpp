
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <cmath>
#include "Table.hpp"
#include "Messages.hpp"

Table::Table() : opened(false), rows(0), cols(0) {}

// for files
void Table::createFile()
{
    std::ofstream file(fileName);

    if (!file)
    {
        std::cout << "Error: cannot create file!\n";
        exit(1);
    }

    data.clear();
    rows = 0;
    cols = 0;
    opened = true;
}

std::string Table::trim(const std::string &value)
{
    size_t start = 0;
    while (start < value.size() && std::isspace(value[start]))
        start++;

    size_t end = value.size();
    while (end > start && std::isspace(value[end - 1]))
        end--;

    return value.substr(start, end - start);
}

void Table::readFromFile(std::ifstream &file, size_t &maxCols)
{
    std::string line;
    size_t currentRowNumber = 1;

    while (std::getline(file, line))
    {
        std::vector<Cell> currentRow;
        std::string cell;
        bool inQuotes = false;

        if (line.empty())
        {
            data.emplace_back();
            maxCols = std::max(maxCols, (size_t)0);
            currentRowNumber++;
            continue;
        }

        for (size_t i = 0; i < line.size(); i++)
        {
            char currentSymbol = line[i];

            if (inQuotes)
            {
                if (currentSymbol == '\\' && i + 1 < line.size())
                {
                    char nextSymbol = line[i + 1];

                    if (nextSymbol == '"' || nextSymbol == '\\')
                    {
                        cell += nextSymbol;
                        i++;
                    }
                    else
                    {
                        cell += currentSymbol;
                    }
                }
                else if (currentSymbol == '"')
                {
                    inQuotes = false;
                }
                else
                {
                    cell += currentSymbol;
                }
            }
            else
            {
                if (currentSymbol == '"')
                {
                    inQuotes = true;
                }
                else if (currentSymbol == ',')
                {
                    Cell newCell;
                    newCell.setValue(cell);

                    if (newCell.getType() == CellType::Unknown && !cell.empty())
                    {
                        printErrorReadingCell(currentRowNumber, currentRow.size() + 1, cell);
                        std::exit(1);
                    }

                    currentRow.push_back(newCell);
                    cell.clear();
                }
                else
                {
                    cell += currentSymbol;
                }
            }
        }

        Cell newCell;
        newCell.setValue(cell);

        if (newCell.getType() == CellType::Unknown && !cell.empty())
        {
            printErrorReadingCell(currentRowNumber, currentRow.size() + 1, cell);
            std::exit(1);
        }

        currentRow.push_back(newCell);
        data.push_back(currentRow);
        maxCols = std::max(maxCols, currentRow.size());
        currentRowNumber++;
    }
}

void Table::open(const std::string &fileName)
{
    this->fileName = fileName;

    std::ifstream file(fileName);

    // if not exists create empty file
    if (!file.is_open())
    {
        createFile();
        return;
    }

    data.clear();
    size_t maxCols = 0;
    readFromFile(file, maxCols);

    // update table state
    rows = data.size();
    cols = maxCols;
    opened = true;
}

void Table::close()
{
    clear();

    fileName.clear();
    opened = false;
}

void Table::save() const
{
    std::ofstream file(fileName);

    if (!file)
    {
        printErrorSavingFile();
        return;
    }

    for (const std::vector<Cell> &currentRow : data)
    {
        for (size_t c = 0; c < currentRow.size(); c++)
        {
            file << currentRow[c].getValue();

            if (c + 1 < currentRow.size())
                file << ",";
        }

        file << "\n";
    }
}

void Table::saveAs(const std::string &newFileName)
{
    fileName = newFileName;
    save();
}

void Table::findMaxColWidths(std::vector<size_t> &colWidths) const
{
    for (size_t row = 0; row < data.size(); row++)
    {
        for (size_t col = 0; col < data[row].size(); col++)
        {
            colWidths[col] = std::max(colWidths[col], getDisplayValue(row, col).size());
        }
    }
}

std::string Table::getDisplayValue(size_t row, size_t col) const
{
    if (row >= data.size() || col >= data[row].size())
        return "";

    const Cell &cell = data[row][col];

    if (cell.getType() != CellType::Formula)
        return cell.getValue();

    try
    {
        return std::to_string(evaluateFormula(cell.getValue()));
    }
    catch (...)
    {
        return "ERROR";
    }
}

void Table::print() const
{
    std::vector<size_t> colWidths(cols, 0);
    findMaxColWidths(colWidths);

    for (size_t row = 0; row < data.size(); row++)
    {
        for (size_t col = 0; col < data[row].size(); col++)
        {
            std::cout << std::left << std::setw(colWidths[col])
                      << getDisplayValue(row, col);

            if (col + 1 < cols)
                std::cout << " | ";
        }

        std::cout << "\n";
    }
}

void Table::edit(size_t row, size_t col, const std::string &value)
{
    Cell temporary;
    temporary.setValue(value);

    if (temporary.getType() == CellType::Unknown)
    {
        printInvalidValue(value);
        return;
    }

    size_t newRows = std::max(rows, row + 1);
    size_t newCols = std::max(cols, col + 1);

    resize(newRows, newCols);

    data[row][col] = temporary;
}

// for cells
void Table::setCell(size_t row, size_t col, const std::string &value)
{
    if (row >= data.size() || col >= data[row].size())
        return;
    data[row][col].setValue(value);
}

std::string Table::getCell(size_t row, size_t col) const
{
    return data[row][col].getValue();
}

size_t Table::getRows() const
{
    return rows;
}

size_t Table::getCols() const
{
    return cols;
}

// states
bool Table::isOpen() const
{
    return opened;
}

std::string Table::getFileName() const
{
    return fileName;
}

void Table::clear()
{
    data.clear();
    rows = 0;
    cols = 0;
}

void Table::resize(size_t newRows, size_t newCols)
{
    data.resize(newRows);

    for (size_t i = 0; i < newRows; i++)
    {
        data[i].resize(newCols);
    }

    rows = newRows;
    cols = newCols;
}

double Table::getNumericValue(size_t row, size_t col) const
{
    if (row >= data.size() || col >= data[row].size())
        return 0;

    const Cell &cell = data[row][col];

    CellType type = cell.getType();

    if (type == CellType::Int || type == CellType::Double)
        return stod(cell.getValue());

    if (type == CellType::Formula)
        return evaluateFormula(cell.getValue());

    return 0;
}

double Table::evaluateFormula(const std::string &formula) const
{
    if (formula.empty() || formula[0] != '=')
        return 0;

    std::string expression = formula.substr(1);

    size_t operatorIndex = expression.find_first_of("+-*/^");

    if (operatorIndex == std::string::npos)
        return 0;

    std::string leftString = expression.substr(0, operatorIndex);
    std::string rightString = expression.substr(operatorIndex + 1);

    double left = getValueFromToken(leftString);
    double right = getValueFromToken(rightString);

    char op = expression[operatorIndex];

    switch (op)
    {
    case '+':
        return left + right;
    case '-':
        return left - right;
    case '*':
        return left * right;
    case '/':
        if (right == 0)
            throw std::runtime_error("Division by zero");
        return left / right;
    case '^':
        return std::pow(left, right);
    }

    return 0;
}

double Table::toNumber(const std::string &token) const
{
    if (token.empty())
        return 0;

    std::string s = token;

    if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
        s = s.substr(1, s.size() - 2);

    // remove spaces
    size_t startIndex = 0;
    while (startIndex < s.size() && std::isspace(s[startIndex]))
        startIndex++;

    size_t endIndex = s.size();
    while (endIndex > startIndex && std::isspace(s[endIndex - 1]))
        endIndex--;

    s = s.substr(startIndex, endIndex - startIndex);

    try
    {
        size_t index = 0;
        double value = std::stod(s, &index);

        if (index != s.size())
            return 0;

        return value;
    }
    catch (...)
    {
        return 0;
    }
}

double Table::getValueFromToken(const std::string &token) const
{
    if (token.empty())
        return 0;

    // cell reference
    if (token.size() >= 2 && token[0] == 'R')
    {
        size_t colPosition = token.find('C');
        if (colPosition != std::string::npos)
        {
            std::string rowString = token.substr(1, colPosition - 1);
            std::string colString = token.substr(colPosition + 1);

            try
            {
                size_t row = std::stoul(rowString);
                size_t col = std::stoul(colString);

                if (row > 0)
                    row--;
                if (col > 0)
                    col--;

                return getNumericValue(row, col);
            }
            catch (...)
            {
                return 0;
            }
        }
    }

    return toNumber(token);
}