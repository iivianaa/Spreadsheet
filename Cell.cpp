#include "Cell.hpp"
#include <string>

void Cell::setValue(const std::string &newValue)
{
    value = newValue;
}

const std::string &Cell::getValue() const
{
    return value;
}