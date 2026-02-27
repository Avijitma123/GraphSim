#include "MatrixParser.hpp"
#include <sstream>
#include <iostream>

std::vector<std::vector<int>> MatrixParser::parse(const std::string& input)
{
    std::vector<std::vector<int>> matrix;
    std::stringstream ss(input);
    std::string line;

    while(std::getline(ss, line))
    {
        if(line.empty()) continue;

        std::stringstream rowStream(line);
        std::vector<int> row;
        int value;

        while(rowStream >> value)
            row.push_back(value);

        if(!row.empty())
            matrix.push_back(row);
    }

    return matrix;
}
