#pragma once
#include <SFML/Graphics.hpp>

class StyleManager
{
private:
    sf::Color fillColor = sf::Color::Green;
    float outlineThickness = 2.f;
public:
    sf::Color GetFillColor() const;
    void SetFillColor(const sf::Color& color);

    float GetOutlineThickness() const;
    void SetOutlineThickness(float thickness);
};
