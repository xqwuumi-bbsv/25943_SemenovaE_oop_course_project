#pragma once
/** @file initial_data.h
 * @brief Built-in data for the first application launch.
 */

#include "recipe_manager.h"

namespace mealplanner {

	/** @brief Creates 12 recipes: three for each of the four meal categories.
	 * @return A new catalog; the caller creates the empty meal plan separately.
	 */
	RecipeManager createInitialCatalog();

}
