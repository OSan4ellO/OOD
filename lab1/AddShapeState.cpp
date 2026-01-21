#include "AddShapeState.h"
#include "Application.h"
#include "Constants.h"
#include <memory>
#include "DragState.h"

void AddShapeState::HandleClick(Application* app, const sf::Vector2f& pos)
{
    sf::Vector2f center(app->GetWindowWidth() / 2.f,
        app->GetWindowHeight() / 2.f);

    std::unique_ptr<Shape> shape;

    switch (type)
    {
    case ShapeType::Circle:
        shape = ShapeFactory::CreateShape(CIRCLE, DEFAULT_CIRCLE_PARAMS);
        break;
    case ShapeType::Rectangle:
        shape = ShapeFactory::CreateShape(RECTANGLE, DEFAULT_RECTANGLE_PARAMS);
        break;
    case ShapeType::Triangle:
        shape = ShapeFactory::CreateShape(TRIANGLE, DEFAULT_TRIANGLE_PARAMS);
        break;
    }

    if (shape)
    {
        sf::FloatRect bounds = shape->GetBounds();
        sf::Vector2f offset(center.x - (bounds.left + bounds.width / 2.f),
            center.y - (bounds.top + bounds.height / 2.f));
        shape->Move(offset);

        app->AddShape(std::move(shape));
        app->ClearSelection();
        app->SelectShapeAt(center, false);

        app->SetCurrentTool(std::make_unique<DragState>());
    }
}
