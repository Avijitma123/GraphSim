#pragma once

#include <memory>
#include "IAlgorithm.hpp"
#include "../core/AlgorithmType.hpp"

class AlgorithmFactory
{
public:
    static std::unique_ptr<IAlgorithm>
    create(AlgorithmType type);
};
