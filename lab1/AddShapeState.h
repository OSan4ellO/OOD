#pragma once
#include "ToolState.h"
#include "ShapeFactory.h"
#include "Shape.h"
#include <SFML/Graphics.hpp>

enum class ShapeType { Circle, Rectangle, Triangle };

class AddShapeState : public ToolState
{
private:
    ShapeType type;

public:
    AddShapeState(ShapeType t) : type(t) {}

    void HandleClick(Application* app, const sf::Vector2f& pos) override;
    void HandleDrag(Application* app, const sf::Vector2f& delta) override {}
    void DrawPreview(Application* app, sf::RenderWindow& window) override {}
};
