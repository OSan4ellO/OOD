#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Shape.h"
#include "ToolState.h"

class UIManager;
class SelectionManager;
class StyleManager;

class Application
{
private:
    static Application* instance;

    sf::RenderWindow window;

    std::vector<std::unique_ptr<Shape>> shapes;
    std::unique_ptr<ToolState> currentTool;

    std::unique_ptr<UIManager> uiManager;
    std::unique_ptr<SelectionManager> selectionManager;
    std::unique_ptr<StyleManager> styleManager;

    bool isDragging = false;
    sf::Vector2f dragOffset;

    Application();
public:
    static Application* GetInstance();

    void Run();

    // Работа с инструментами
    void SetCurrentTool(std::unique_ptr<ToolState> tool);
    ToolState* GetCurrentTool() const;

    // Работа с фигурами
    void AddShape(std::unique_ptr<Shape> shape);
    std::vector<Shape*>& GetShapes();
    std::vector<Shape*>& GetSelectedShapes();
    void ClearSelection();
    void SelectShapeAt(const sf::Vector2f& pos, bool shiftPressed);

    // Работа с UI и стилями
    bool CheckUIButtonClick(const sf::Vector2f& pos);
    void DrawUI();

    sf::Color GetCurrentFillColor() const;
    void SetCurrentFillColor(const sf::Color& color);

    float GetCurrentOutlineThickness() const;
    void SetCurrentOutlineThickness(float thickness);

    float GetWindowWidth() const;
    float GetWindowHeight() const;

private:
    void LoadShapes();
    void SaveResults();
    void ProcessEvents();
    void Render();
};
