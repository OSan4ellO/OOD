#include "ShapeComposite.h"
#include <algorithm>
#include <SFML/Graphics.hpp>
#include "Constants.h"

void ShapeComposite::Add(std::unique_ptr<Shape> shape)
{
    children.push_back(std::move(shape));
}

void ShapeComposite::Remove(Shape* shape)
{
    children.erase(
        std::remove_if(
            children.begin(),
            children.end(),
            [&](const std::unique_ptr<Shape>& ptr)
            {
                return ptr.get() == shape;
            }
        ),
        children.end()
    );
}

std::vector<std::unique_ptr<Shape>> ShapeComposite::ReleaseChildren()
{
    std::vector<std::unique_ptr<Shape>> result = std::move(children);
    children.clear();
    return result;
}

double ShapeComposite::Area() const
{
    double total = 0;
    for (auto& child : children)
        total += child->Area();
    return total;
}

double ShapeComposite::Perimeter() const
{
    double total = 0;
    for (auto& child : children)
        total += child->Perimeter();
    return total;
}

void ShapeComposite::Draw(sf::RenderWindow& window) const
{
    for (auto& child : children)
        child->Draw(window);
}

std::string ShapeComposite::GetName() const
{
    return COMPOSITE;
}

sf::FloatRect ShapeComposite::GetBounds() const
{
    if (children.empty()) return sf::FloatRect();

    sf::FloatRect bounds = children[0]->GetBounds();
    for (size_t i = 1; i < children.size(); ++i)
    {
        sf::FloatRect b = children[i]->GetBounds();
        float left = std::min(bounds.left, b.left);
        float top = std::min(bounds.top, b.top);
        float right = std::max(bounds.left + bounds.width, b.left + b.width);
        float bottom = std::max(bounds.top + bounds.height, b.top + b.height);
        bounds.left = left;
        bounds.top = top;
        bounds.width = right - left;
        bounds.height = bottom - top;
    }
    return bounds;
}

void ShapeComposite::Move(const sf::Vector2f& offset)
{
    for (auto& child : children)
        child->Move(offset);
}

void ShapeComposite::SetFillColor(const sf::Color& color)
{
    for (auto& child : children)
        child->SetFillColor(color);
}

void ShapeComposite::SetOutlineColor(const sf::Color& color)
{
    for (auto& child : children)
        child->SetOutlineColor(color);
}

void ShapeComposite::SetOutlineThickness(float thickness)
{
    for (auto& child : children)
        child->SetOutlineThickness(thickness);
}

sf::Color ShapeComposite::GetFillColor() const
{
    return children.empty() ? sf::Color::Transparent : children[0]->GetFillColor();
}

sf::Color ShapeComposite::GetOutlineColor() const
{
    return children.empty() ? sf::Color::Transparent : children[0]->GetOutlineColor();
}

float ShapeComposite::GetOutlineThickness() const
{
    return children.empty() ? 0.f : children[0]->GetOutlineThickness();
}
