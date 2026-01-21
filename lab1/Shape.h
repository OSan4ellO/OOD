#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Shape
{
public:
    virtual ~Shape() = default;

    virtual double Area() const = 0;
    virtual double Perimeter() const = 0;
    virtual void Draw(sf::RenderWindow& window) const = 0;
    virtual std::string GetName() const = 0;

    virtual sf::FloatRect GetBounds() const = 0;
    virtual void Move(const sf::Vector2f& offset) = 0;

    virtual void SetFillColor(const sf::Color& color) = 0;
    virtual void SetOutlineColor(const sf::Color& color) = 0;
    virtual void SetOutlineThickness(float thickness) = 0;

    virtual sf::Color GetFillColor() const = 0;
    virtual sf::Color GetOutlineColor() const = 0;
    virtual float GetOutlineThickness() const = 0;
};
