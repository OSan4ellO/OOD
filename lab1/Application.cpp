#include "Application.h"
#include "Parser.h"
#include "Constants.h"
#include "ShapeComposite.h"
#include "AddShapeState.h"
#include "FillState.h"
#include "ShapeFactory.h"
#include "UIManager.h"
#include "SelectionManager.h"
#include "StyleManager.h"

#include <fstream>
#include <iomanip>
#include <algorithm>
#include <SFML/Window/Keyboard.hpp>

Application* Application::instance = nullptr;

Application* Application::GetInstance()
{
    if (!instance)
        instance = new Application();
    return instance;
}

Application::Application()
    : window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), WINDOW_NAME)
{
    window.clear(WINDOW_COLOR);

    uiManager = std::make_unique<UIManager>();
    selectionManager = std::make_unique<SelectionManager>();
    styleManager = std::make_unique<StyleManager>();

    currentTool = nullptr; // Drag по умолчанию
}

void Application::Run()
{
    LoadShapes();
    SaveResults();

    while (window.isOpen())
    {
        ProcessEvents();
        Render();
    }
}

void Application::LoadShapes()
{
    shapes = Parser::Parse(INPUT_FILE_NAME);
}

void Application::SaveResults()
{
    std::ofstream out(OUTPUT_FILE_NAME);
    out << std::fixed << std::setprecision(2);
    for (auto& shape : shapes)
        out << shape->GetName() << COLON_SYMBOL << shape->Perimeter() << COMMA_SYMBOL << shape->Area() << std::endl;
}

void Application::AddShape(std::unique_ptr<Shape> shape)
{
    shape->SetFillColor(styleManager->GetFillColor());
    shape->SetOutlineThickness(styleManager->GetOutlineThickness());
    shapes.push_back(std::move(shape));
}

std::vector<Shape*>& Application::GetShapes()
{
    return reinterpret_cast<std::vector<Shape*>&>(shapes);
}

std::vector<Shape*>& Application::GetSelectedShapes()
{
    return selectionManager->GetSelectedShapes();
}

void Application::ClearSelection()
{
    selectionManager->Clear();
}

void Application::SelectShapeAt(const sf::Vector2f& pos, bool shiftPressed)
{
    selectionManager->SelectAt(shapes, pos, shiftPressed);
}

void Application::SetCurrentTool(std::unique_ptr<ToolState> tool)
{
    currentTool = std::move(tool);
}

ToolState* Application::GetCurrentTool() const
{
    return currentTool.get();
}

sf::Color Application::GetCurrentFillColor() const
{
    return styleManager->GetFillColor();
}

void Application::SetCurrentFillColor(const sf::Color& color)
{
    styleManager->SetFillColor(color);
}

float Application::GetCurrentOutlineThickness() const
{
    return styleManager->GetOutlineThickness();
}

void Application::SetCurrentOutlineThickness(float thickness)
{
    styleManager->SetOutlineThickness(thickness);
    for (auto* s : GetSelectedShapes())
        s->SetOutlineThickness(thickness);
}

float Application::GetWindowWidth() const
{
    return window.getSize().x;
}

float Application::GetWindowHeight() const
{
    return window.getSize().y;
}

bool Application::CheckUIButtonClick(const sf::Vector2f& pos)
{
    int btnIndex = uiManager->HandleClick(pos);
    if (btnIndex < 0)
        return false;

    // AddShape кнопки
    if (btnIndex >= 0 && btnIndex <= 2)
    {
        auto addTool = std::make_unique<AddShapeState>(static_cast<ShapeType>(btnIndex));
        addTool->HandleClick(this, sf::Vector2f(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2));
        currentTool = nullptr; // возвращаем Drag
    }
    // Fill
    else if (btnIndex == 3)
    {
        auto fillTool = std::make_unique<FillState>(styleManager->GetFillColor());
        fillTool->HandleClick(this, sf::Vector2f(0, 0));
    }
    // Цвета
    else if (btnIndex >= 4 && btnIndex <= 7)
    {
        sf::Color colors[] = { sf::Color::Red, sf::Color::Green, sf::Color::Blue, sf::Color::Yellow };
        styleManager->SetFillColor(colors[btnIndex - 4]);
    }
    // Толщина
    else if (btnIndex >= 8 && btnIndex <= 10)
    {
        float thicknesses[] = { 2.f, 4.f, 6.f };
        styleManager->SetOutlineThickness(thicknesses[btnIndex - 8]);
        for (auto* s : GetSelectedShapes())
            s->SetOutlineThickness(styleManager->GetOutlineThickness());
    }

    return true;
}

void Application::DrawUI()
{
    uiManager->Draw(window, styleManager->GetFillColor(), styleManager->GetOutlineThickness());
}

void Application::ProcessEvents()
{
    sf::Event event;
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    bool shiftPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift);

    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window.close();

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left)
        {
            if (!CheckUIButtonClick(mousePos))
            {
                if (currentTool)
                    currentTool->HandleClick(this, mousePos);
                else
                    SelectShapeAt(mousePos, shiftPressed);
            }
            dragOffset = mousePos;
        }

        if (event.type == sf::Event::MouseMoved)
        {
            sf::Vector2f delta = mousePos - dragOffset;

            if (!currentTool && !GetSelectedShapes().empty() && sf::Mouse::isButtonPressed(sf::Mouse::Left))
            {
                for (auto* s : GetSelectedShapes())
                    s->Move(delta);
            }

            dragOffset = mousePos;
        }

        // Ctrl+G → группировка
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) &&
            sf::Keyboard::isKeyPressed(sf::Keyboard::G) &&
            !GetSelectedShapes().empty())
        {
            auto group = std::make_unique<ShapeComposite>();
            for (auto* s : GetSelectedShapes())
            {
                auto it = std::find_if(shapes.begin(), shapes.end(),
                    [&](auto& ptr) { return ptr.get() == s; });
                if (it != shapes.end())
                {
                    group->Add(std::move(*it));
                    shapes.erase(it);
                }
            }
            shapes.push_back(std::move(group));
            ClearSelection();
        }

        // Ctrl+U → разгруппировка
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) &&
            sf::Keyboard::isKeyPressed(sf::Keyboard::U) &&
            !GetSelectedShapes().empty())
        {
            std::vector<Shape*> toRemove;
            for (auto* s : GetSelectedShapes())
            {
                if (auto comp = dynamic_cast<ShapeComposite*>(s))
                {
                    auto children = comp->ReleaseChildren();
                    for (auto& child : children)
                        shapes.push_back(std::move(child));
                    toRemove.push_back(s);
                }
            }

            for (auto* r : toRemove)
            {
                shapes.erase(std::remove_if(shapes.begin(), shapes.end(),
                    [&](auto& ptr) { return ptr.get() == r; }),
                    shapes.end());
            }
            ClearSelection();
        }
    }
}

void Application::Render()
{
    window.clear(WINDOW_COLOR);

    for (auto& shape : shapes)
        shape->Draw(window);

    for (auto* s : GetSelectedShapes())
    {
        sf::FloatRect bounds = s->GetBounds();
        sf::RectangleShape frame;
        frame.setPosition(bounds.left, bounds.top);
        frame.setSize(sf::Vector2f(bounds.width, bounds.height));
        frame.setFillColor(sf::Color::Transparent);
        frame.setOutlineColor(sf::Color::Black);
        frame.setOutlineThickness(2.f);
        window.draw(frame);
    }

    DrawUI();

    if (currentTool)
        currentTool->DrawPreview(this, window);

    window.display();
}
