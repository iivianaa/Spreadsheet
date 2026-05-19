#pragma once
#include <string>

class Cell
{
public:
    void setValue(const std::string &newValue);
    const std::string &getValue() const;

private:
    std::string value;
};