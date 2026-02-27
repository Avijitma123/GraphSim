#pragma once

#include <vector>
#include <string>

class MatrixParser
{
public:
    static std::vector<std::vector<int>> parse(const std::string& input);
};
