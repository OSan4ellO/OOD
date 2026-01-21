#include "DragState.h"
#include "Application.h"
#include <SFML/Window/Keyboard.hpp>

void DragState::HandleClick(Application* app, const sf::Vector2f& mousePos)
{
    bool shiftPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift);
    app->SelectShapeAt(mousePos, shiftPressed);
}

void DragState::HandleDrag(Application* app, const sf::Vector2f& delta)
{
    auto selected = app->GetSelectedShapes();
    if (!selected.empty())
        selected[0]->Move(delta);
}

