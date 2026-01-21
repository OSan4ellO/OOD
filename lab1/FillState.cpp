#include "FillState.h"
#include "Application.h"
#include "DragState.h"

void FillState::HandleClick(Application* app, const sf::Vector2f& pos)
{
    for (auto* s : app->GetSelectedShapes())
    {
        s->SetFillColor(fillColor);
    }

    app->SetCurrentTool(std::make_unique<DragState>());
}
