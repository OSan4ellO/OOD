#pragma once
#include "ToolState.h"
#include <SFML/Graphics.hpp>

class FillState : public ToolState
{
private:
    sf::Color fillColor;

public:
    FillState(const sf::Color& color) : fillColor(color) {}

    void HandleClick(Application* app, const sf::Vector2f& pos) override;
    void HandleDrag(Application* app, const sf::Vector2f& delta) override {}
    void DrawPreview(Application* app, sf::RenderWindow& window) override {}
};
