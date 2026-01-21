#pragma once
#include "Shape.h"
#include <SFML/Graphics.hpp>
#include <string>

class Rectangle : public Shape
{
private:
    sf::RectangleShape shape;
    float width, height;

public:
    Rectangle(const std::string& params);

    double Area() const override;
    double Perimeter() const override;
    void Draw(sf::RenderWindow& window) const override;
    std::string GetName() const override;

    sf::FloatRect GetBounds() const override;
    void Move(const sf::Vector2f& offset) override;

    void SetFillColor(const sf::Color& color) override;
    void SetOutlineColor(const sf::Color& color) override;
    void SetOutlineThickness(float thickness) override;

    sf::Color GetFillColor() const override;
    sf::Color GetOutlineColor() const override;
    float GetOutlineThickness() const override;
};
