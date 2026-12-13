#pragma once
/** @file data_storage.h
 * @brief Versioned local storage of the catalog and meal plan.
 */

#include "recipe_manager.h"
#include "meal_plan.h"
#include <string>

namespace mealplanner {

    /** @brief Writes the catalog and plan in MEALPLANNER version 3 format.
     * @param filename UTF-8 path to the destination file.
     * @param manager Catalog to save.
     * @param plan Daily menus with full recipe snapshots.
     * @throws std::runtime_error If data limits are exceeded or writing fails.
     * @note The destination is overwritten; writing is not an atomic file replacement.
     */
    void saveData(const std::string& filename, const RecipeManager& manager, const MealPLan& plan);

    /** @brief Loads format versions 1 to 3, replacing the supplied objects.
     * @param filename UTF-8 path to an existing data file.
     * @param manager Receives the loaded catalog after successful validation.
     * @param plan Receives the loaded menus after successful validation.
     * @throws std::runtime_error If reading fails or the format is invalid.
     * @throws std::invalid_argument If a stored domain value is invalid.
     * @note Validation failure leaves the supplied catalog and plan unchanged.
     */
    void loadData(const std::string& filename, RecipeManager& manager, MealPLan& plan);

}
