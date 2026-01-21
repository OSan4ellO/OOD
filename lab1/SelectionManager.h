#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Shape.h"

class SelectionManager
{
private:
    std::vector<Shape*> selectedShapes;
public:
    void SelectAt(const std::vector<std::unique_ptr<Shape>>& shapes, const sf::Vector2f& pos, bool shiftPressed);
    void Clear();
    std::vector<Shape*>& GetSelectedShapes();
};
