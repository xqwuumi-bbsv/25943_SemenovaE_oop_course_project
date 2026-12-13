#pragma once

#include "recipe_manager.h"
#include "meal_plan.h"

namespace mealplanner {
    int runGui(RecipeManager& manager, MealPLan& plan, const std::string& filename);
}
