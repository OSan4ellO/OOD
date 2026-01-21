#include "UIManager.h"
#include "Constants.h"

UIManager::UIManager()
{
    font.loadFromFile("arial.ttf");

    // Add Shapes
    std::string addLabels[] = { "Circle", "Rectangle", "Triangle" };
    for (int i = 0; i < 3; ++i)
    {
        sf::RectangleShape btn(sf::Vector2f(140, 30));
        btn.setPosition(WINDOW_WIDTH - 160, 50 + i * 40);
        btn.setFillColor(sf::Color(200, 200, 200));
        buttons.push_back(btn);

        sf::Text text;
        text.setFont(font);
        text.setString(addLabels[i]);
        text.setCharacterSize(14);
        text.setFillColor(sf::Color::Black);
        text.setPosition(btn.getPosition().x + 10, btn.getPosition().y + 5);
        buttonTexts.push_back(text);
    }

    // Fill
    sf::RectangleShape fillBtn(sf::Vector2f(140, 30));
    fillBtn.setPosition(WINDOW_WIDTH - 160, 50 + 3 * 40);
    fillBtn.setFillColor(sf::Color(200, 200, 200));
    buttons.push_back(fillBtn);

    sf::Text fillText;
    fillText.setFont(font);
    fillText.setString("Fill");
    fillText.setCharacterSize(14);
    fillText.setFillColor(sf::Color::Black);
    fillText.setPosition(fillBtn.getPosition().x + 10, fillBtn.getPosition().y + 5);
    buttonTexts.push_back(fillText);

    // Colors (цветные кнопки)
    std::string colorLabels[] = { "Red", "Green", "Blue", "Yellow" };
    sf::Color colorValues[] = { sf::Color::Red, sf::Color::Green, sf::Color::Blue, sf::Color::Yellow };
    for (int i = 0; i < 4; ++i)
    {
        sf::RectangleShape btn(sf::Vector2f(140, 30));
        btn.setPosition(WINDOW_WIDTH - 160, 50 + (4 + i) * 40);
        btn.setFillColor(colorValues[i]); // вот тут красим кнопки
        buttons.push_back(btn);

        sf::Text text;
        text.setFont(font);
        text.setString(colorLabels[i]);
        text.setCharacterSize(14);
        text.setFillColor(sf::Color::Black);
        text.setPosition(btn.getPosition().x + 10, btn.getPosition().y + 5);
        buttonTexts.push_back(text);
    }

    // Thickness
    std::string thicknessLabels[] = { "Thin", "Medium", "Thick" };
    for (int i = 0; i < 3; ++i)
    {
        sf::RectangleShape btn(sf::Vector2f(140, 30));
        btn.setPosition(WINDOW_WIDTH - 160, 50 + (8 + i) * 40);
        btn.setFillColor(sf::Color(200, 200, 200));
        buttons.push_back(btn);

        sf::Text text;
        text.setFont(font);
        text.setString(thicknessLabels[i]);
        text.setCharacterSize(14);
        text.setFillColor(sf::Color::Black);
        text.setPosition(btn.getPosition().x + 10, btn.getPosition().y + 5);
        buttonTexts.push_back(text);
    }
}

void UIManager::Draw(sf::RenderWindow& window, const sf::Color& currentFill, float currentThickness)
{
    // Индексы кнопок
    int colorStart = 4, colorEnd = 7;
    int thicknessStart = 8, thicknessEnd = 10;

    for (size_t i = 0; i < buttons.size(); ++i)
    {
        // по умолчанию рамка прозрачная
        buttons[i].setOutlineColor(sf::Color::Transparent);
        buttons[i].setOutlineThickness(0.f);

        // Цвет выделения кнопки цвета
        if (i >= colorStart && i <= colorEnd)
        {
            sf::Color buttonColor = buttons[i].getFillColor();
            if (buttonColor == currentFill)
            {
                buttons[i].setOutlineColor(sf::Color::Black);
                buttons[i].setOutlineThickness(3.f);
            }
        }

        // Цвет выделения кнопки толщины
        if (i >= thicknessStart && i <= thicknessEnd)
        {
            float thicknesses[] = { 2.f, 4.f, 6.f };
            if (thicknesses[i - thicknessStart] == currentThickness)
            {
                buttons[i].setOutlineColor(sf::Color::Black);
                buttons[i].setOutlineThickness(3.f);
            }
        }

        window.draw(buttons[i]);
        window.draw(buttonTexts[i]);
    }
}


int UIManager::HandleClick(const sf::Vector2f& pos)
{
    for (size_t i = 0; i < buttons.size(); ++i)
        if (buttons[i].getGlobalBounds().contains(pos))
            return static_cast<int>(i);

    return -1;
}
