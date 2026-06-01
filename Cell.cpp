#include <iostream>
#include <string>
#include <cctype>
#include "Cell.hpp"

bool Cell::isNumber(const std::string &s)
{
    if (s.empty())
        return false;

    bool hasDigit = false;
    bool hasDot = false;
    bool hasSign = s[0] == '+' || s[0] == '-';

    size_t i = hasSign ? 1 : 0;

    while (i < s.size())
    {
        if (std::isdigit(s[i]))
        {
            hasDigit = true;
        }
        else if (s[i] == '.')
        {
            if (hasDot || i == (hasSign ? 1 : 0) || i == s.size() - 1)
                return false;

            hasDot = true;
        }
        else
        {
            return false;
        }

        i++;
    }

    return hasDigit;
}

void Cell::setValue(const std::string &newValue)
{
    value = newValue;

    if (!value.empty() && value.back() == '\r')
        value.pop_back();

    if (value.empty())
    {
        type = CellType::Empty;
        return;
    }

    if (value.size() > 0 && value[0] == '=')
    {
        type = CellType::Formula;
        return;
    }
    
    if (isNumber(value))
    {
        type = (value.find('.') != std::string::npos) ? CellType::Double : CellType::Int;
        return;
    }

    type = CellType::String;
}

const std::string &Cell::getValue() const
{
    return value;
}

CellType Cell::getType() const
{
    return type;
}