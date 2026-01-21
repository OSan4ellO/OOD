#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class UIManager
{
private:
    std::vector<sf::RectangleShape> buttons;
    std::vector<sf::Text> buttonTexts;
    sf::Font font;

public:
    UIManager();

    void Draw(sf::RenderWindow& window, const sf::Color& currentFill, float currentThickness);
    int HandleClick(const sf::Vector2f& pos); // возвращает индекс кнопки или -1
};
