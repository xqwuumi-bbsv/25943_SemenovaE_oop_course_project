#pragma once
/** @file gui.h
 * @brief Qt application entry point.
 */

#include "recipe_manager.h"
#include "meal_plan.h"

namespace mealplanner {
    /** @brief Runs the GUI until the main window closes.
     * @param manager Catalog kept alive by the caller.
     * @param plan Working meal plan kept alive by the caller.
     * @param filename UTF-8 path used for local persistence.
     * @return Qt event-loop exit code.
     */
    int runGui(RecipeManager& manager, MealPLan& plan, const std::string& filename);
}
