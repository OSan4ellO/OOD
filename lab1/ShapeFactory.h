#pragma once
#include <memory>
#include <string>
#include "Shape.h"

class ShapeFactory 
{
public:
    static std::unique_ptr<Shape> CreateShape(const std::string& type, const std::string& params);
};
