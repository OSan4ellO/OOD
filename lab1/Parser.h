#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Shape.h"

class Parser 
{
public:
    static std::vector<std::unique_ptr<Shape>> Parse(const std::string& filename);
};