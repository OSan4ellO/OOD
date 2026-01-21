#pragma once
#include <memory>
#include "Shape.h"

class Command
{
public:
    virtual ~Command() = default;
    virtual void Execute() = 0;
};
