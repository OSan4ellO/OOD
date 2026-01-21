#include "RectangleAdapter.h"
#include "Constants.h"
#include <cmath>
#include <algorithm>
#include <cstdio>

Rectangle::Rectangle(const std::string& params)
{
    int x1, y1, x2, y2;
    sscanf_s(params.c_str(), RECTANGLE_FORMAT, &x1, &y1, &x2, &y2);

    width = std::abs(x2 - x1);
    height = std::abs(y2 - y1);
    shape.setSize(sf::Vector2f(width, height));
    shape.setPosition(std::min(x1, x2), std::min(y1, y2));

    shape.setFillColor(sf::Color(RECTANGLE_COLOR));
    shape.setOutlineColor(sf::Color::Black);
    shape.setOutlineThickness(2.f);
}

double Rectangle::Area() const
{
    return width * height;
}

double Rectangle::Perimeter() const
{
    return 2 * (width + height);
}

void Rectangle::Draw(sf::RenderWindow& window) const
{
    window.draw(shape);
}

std::string Rectangle::GetName() const
{
    return RECTANGLE;
}

sf::FloatRect Rectangle::GetBounds() const
{
    return shape.getGlobalBounds();
}

void Rectangle::Move(const sf::Vector2f& offset)
{
    shape.move(offset);
}


void Rectangle::SetFillColor(const sf::Color& color)
{
    shape.setFillColor(color);
}

void Rectangle::SetOutlineColor(const sf::Color& color)
{
    shape.setOutlineColor(color);
}

void Rectangle::SetOutlineThickness(float thickness)
{
    shape.setOutlineThickness(thickness);
}

sf::Color Rectangle::GetFillColor() const
{
    return shape.getFillColor();
}

sf::Color Rectangle::GetOutlineColor() const
{
    return shape.getOutlineColor();
}

float Rectangle::GetOutlineThickness() const
{
    return shape.getOutlineThickness();
}
