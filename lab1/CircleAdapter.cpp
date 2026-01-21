#include "CircleAdapter.h"
#include "Constants.h"
#define _USE_MATH_DEFINES 
#include <cmath>
#include <cstdio>
#include "math.h"

Circle::Circle(const std::string& params)
{
    int cx, cy, r;
    sscanf_s(params.c_str(), CIRCLE_FORMAT, &cx, &cy, &r);

    radius = r;
    shape.setRadius(radius);
    shape.setPosition(cx, cy);
    shape.setOrigin(radius, radius);

    shape.setFillColor(sf::Color(CIRCLE_COLOR));
    shape.setOutlineColor(sf::Color::Black);
    shape.setOutlineThickness(2.f);
}

double Circle::Area() const
{
    return M_PI * radius * radius;
}

double Circle::Perimeter() const
{
    return 2 * M_PI * radius;
}

void Circle::Draw(sf::RenderWindow& window) const
{
    window.draw(shape);
}

std::string Circle::GetName() const
{
    return CIRCLE;
}

sf::FloatRect Circle::GetBounds() const
{
    return shape.getGlobalBounds();
}

void Circle::Move(const sf::Vector2f& offset)
{
    shape.move(offset);
}

void Circle::SetFillColor(const sf::Color& color)
{
    shape.setFillColor(color);
}

void Circle::SetOutlineColor(const sf::Color& color)
{
    shape.setOutlineColor(color);
}

void Circle::SetOutlineThickness(float thickness)
{
    shape.setOutlineThickness(thickness);
}

sf::Color Circle::GetFillColor() const
{
    return shape.getFillColor();
}

sf::Color Circle::GetOutlineColor() const
{
    return shape.getOutlineColor();
}

float Circle::GetOutlineThickness() const
{
    return shape.getOutlineThickness();
}
