#pragma once
#include "Shape.h"
#include <vector>
#include <memory>

class ShapeComposite : public Shape
{
private:
    std::vector<std::unique_ptr<Shape>> children;

public:
    ShapeComposite() = default;

    void Add(std::unique_ptr<Shape> shape);
    void Remove(Shape* shape);
    std::vector<std::unique_ptr<Shape>> ReleaseChildren();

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
