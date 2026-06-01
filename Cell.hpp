#pragma once
#include <string>
#include "CellType.hpp"

class Cell
{
public:
    void setValue(const std::string &newValue);
    const std::string &getValue() const;

    CellType getType() const;

private:
    std::string value;
    CellType type = CellType::Empty;

    bool isNumber(const std::string &s);
};