#pragma once
/** @file recipe_manager.h
 * @brief Catalog operations and the context of the Strategy pattern.
 */

#include "recipe.h"
#include "recipe_filter.h"
#include <vector>
#include <optional>

namespace mealplanner {

	/** @brief Owns recipes with unique, case-sensitive names.
	 * @details Uses RecipeFilter as the Strategy interface for flexible search.
	 */
	class RecipeManager {
	private:
		std::vector<Recipe> recipes;
	public:
		/** @brief Adds a recipe copy.
		 * @throws std::invalid_argument If the name already exists.
		 */
		void addRecipe(const Recipe& new_recipe);

		/** @brief Returns the catalog in insertion order. */
		const std::vector<Recipe>& getRecipes() const;

		/** @brief Returns a recipe copy, or no value if the exact name is absent. */
		std::optional<Recipe> findRecipeByName(const std::string& name) const;

		/** @brief Applies the chosen Strategy through its virtual matches method. */
		std::vector<Recipe> findRecipes(const RecipeFilter& filter) const;

		/** @brief Removes the named recipe; returns false when it is absent. */
		bool removeRecipeByName(const std::string& name);

		/** @brief Replaces a recipe, allowing a rename.
		 * @return False if the old name is absent or the new name belongs to another recipe.
		 */
		bool updateRecipeByName(const std::string& name, const Recipe& updated_recipe);
	};

}
