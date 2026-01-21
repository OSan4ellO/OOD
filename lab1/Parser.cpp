#include "Parser.h"
#include "ShapeFactory.h"
#include <fstream>
#include <string>
#include "Constants.h"

std::vector<std::unique_ptr<Shape>> Parser::Parse(const std::string& filename) 
{
    std::vector<std::unique_ptr<Shape>> shapes;
    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line)) 
    {
        size_t colonPos = line.find(COLON_SYMBOL);
        if (colonPos == std::string::npos) continue;

        std::string type = line.substr(0, colonPos);
        std::string params = line.substr(colonPos + 1);

        auto shape = ShapeFactory::CreateShape(type, params);
        if (shape) 
        {
            shapes.push_back(std::move(shape));
        }
    }
    return shapes;
}