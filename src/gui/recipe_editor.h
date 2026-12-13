#pragma once

#include "recipe_manager.h"
#include <optional>
class QWidget;
namespace mealplanner {
    std::optional<Recipe> editRecipe(QWidget* owner, const std::optional<Recipe>& original, const RecipeManager& manager);
}
