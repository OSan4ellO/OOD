#pragma once
#include <SFML/Graphics.hpp>

class Application;

class ToolState
{
public:
    virtual ~ToolState() = default;

    virtual void HandleClick(Application* app, const sf::Vector2f& pos) = 0;
    virtual void HandleDrag(Application* app, const sf::Vector2f& delta) = 0;
    virtual void DrawPreview(Application* app, sf::RenderWindow& window) {}
};
