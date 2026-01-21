#include "StyleManager.h"

sf::Color StyleManager::GetFillColor() const
{
    return fillColor;
}

void StyleManager::SetFillColor(const sf::Color& color)
{
    fillColor = color;
}

float StyleManager::GetOutlineThickness() const
{
    return outlineThickness;
}

void StyleManager::SetOutlineThickness(float thickness)
{
    outlineThickness = thickness;
}
