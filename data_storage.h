#pragma once

#include "recipe_manager.h"
#include "meal_plan.h"
#include <string>

namespace mealplanner {

    void saveData(const std::string& filename, const RecipeManager& manager, const MealPLan& plan);

    void loadData(const std::string& filename, RecipeManager& manager, MealPLan& plan);

}
