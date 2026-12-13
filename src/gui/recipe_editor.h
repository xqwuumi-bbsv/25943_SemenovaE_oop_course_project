#pragma once
/** @file recipe_editor.h
 * @brief Recipe creation and editing dialog.
 */

#include "recipe_manager.h"
#include <optional>
class QWidget;
namespace mealplanner {
    /** @brief Opens a validated recipe editor without modifying the catalog.
     * @param owner Parent window for the modal dialog.
     * @param original Existing recipe, or no value when creating one.
     * @param manager Catalog used to check name uniqueness.
     * @return Edited recipe on acceptance, or no value on cancellation.
     */
    std::optional<Recipe> editRecipe(QWidget* owner, const std::optional<Recipe>& original, const RecipeManager& manager);
}
