#include "TriangleAdapter.h"
#include "Constants.h"
#include <cmath>
#include <cstdio>

Triangle::Triangle(const std::string& params)
{
    int x1, y1, x2, y2, x3, y3;
    sscanf_s(params.c_str(), TRIANGLE_FORMAT, &x1, &y1, &x2, &y2, &x3, &y3);

    p1 = sf::Vector2f(x1, y1);
    p2 = sf::Vector2f(x2, y2);
    p3 = sf::Vector2f(x3, y3);

    shape.setPointCount(3);
    shape.setPoint(0, p1);
    shape.setPoint(1, p2);
    shape.setPoint(2, p3);

    shape.setFillColor(sf::Color(TRIANGLE_COLOR));
    shape.setOutlineColor(sf::Color::Black);
    shape.setOutlineThickness(2.f);
}

double Triangle::Area() const
{
    return std::abs((p1.x * (p2.y - p3.y) +
        p2.x * (p3.y - p1.y) +
        p3.x * (p1.y - p2.y)) / 2.0);
}

double Triangle::Perimeter() const
{
    float s1 = std::sqrt(std::pow(p2.x - p1.x, 2) + std::pow(p2.y - p1.y, 2));
    float s2 = std::sqrt(std::pow(p3.x - p2.x, 2) + std::pow(p3.y - p2.y, 2));
    float s3 = std::sqrt(std::pow(p1.x - p3.x, 2) + std::pow(p1.y - p3.y, 2));
    return s1 + s2 + s3;
}

void Triangle::Draw(sf::RenderWindow& window) const
{
    window.draw(shape);
}

std::string Triangle::GetName() const
{
    return TRIANGLE;
}

sf::FloatRect Triangle::GetBounds() const
{
    return shape.getGlobalBounds();
}

void Triangle::Move(const sf::Vector2f& offset)
{
    p1 += offset; p2 += offset; p3 += offset;
    shape.setPoint(0, p1); shape.setPoint(1, p2); shape.setPoint(2, p3);
}

void Triangle::SetFillColor(const sf::Color& color)
{
    shape.setFillColor(color);
}

void Triangle::SetOutlineColor(const sf::Color& color)
{
    shape.setOutlineColor(color);
}

void Triangle::SetOutlineThickness(float thickness)
{
    shape.setOutlineThickness(thickness);
}

sf::Color Triangle::GetFillColor() const
{
    return shape.getFillColor();
}

sf::Color Triangle::GetOutlineColor() const
{
    return shape.getOutlineColor();
}

float Triangle::GetOutlineThickness() const
{
    return shape.getOutlineThickness();
}
