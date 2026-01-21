#pragma once
#include "Command.h"
#include "Shape.h"
#include <vector>
#include <SFML/Graphics.hpp>

class ChangeFillColorCommand : public Command
{
private:
    std::vector<Shape*> targets;
    sf::Color color;

public:
    ChangeFillColorCommand(const std::vector<Shape*>& shapes, sf::Color c)
        : targets(shapes), color(c) {
    }

    void Execute() override
    {
        for (auto* s : targets)
            s->SetFillColor(color);
    }
};
