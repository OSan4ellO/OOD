#pragma once
#include "ToolState.h"

class DragState : public ToolState
{
public:
    void HandleClick(Application* app, const sf::Vector2f& pos) override;
    void HandleDrag(Application* app, const sf::Vector2f& delta) override;
};
