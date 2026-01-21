#include "ShapeFactory.h"
#include "TriangleAdapter.h"
#include "RectangleAdapter.h"
#include "CircleAdapter.h"
#include <memory>
#include <string>
#include "Constants.h"

std::unique_ptr<Shape> ShapeFactory::CreateShape(const std::string& type, const std::string& params) 
{
    if (type == TRIANGLE) return std::make_unique<Triangle>(params);
    if (type == RECTANGLE) return std::make_unique<Rectangle>(params);
    if (type == CIRCLE) return std::make_unique<Circle>(params);
    return nullptr;
}
