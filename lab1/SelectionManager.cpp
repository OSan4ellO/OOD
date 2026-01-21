#include "SelectionManager.h"
#include <algorithm>

void SelectionManager::SelectAt(const std::vector<std::unique_ptr<Shape>>& shapes,
    const sf::Vector2f& pos, bool shiftPressed)
{
    bool found = false;
    for (auto it = shapes.rbegin(); it != shapes.rend(); ++it)
    {
        if ((*it)->GetBounds().contains(pos))
        {
            found = true;
            Shape* shp = it->get();
            if (shiftPressed)
            {
                if (std::find(selectedShapes.begin(), selectedShapes.end(), shp) == selectedShapes.end())
                    selectedShapes.push_back(shp);
            }
            else
            {
                selectedShapes.clear();
                selectedShapes.push_back(shp);
            }
            break;
        }
    }
    if (!found && !shiftPressed)
        selectedShapes.clear();
}

void SelectionManager::Clear()
{
    selectedShapes.clear();
}

std::vector<Shape*>& SelectionManager::GetSelectedShapes()
{
    return selectedShapes;
}
