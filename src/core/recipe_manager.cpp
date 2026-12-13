/** @file recipe_manager.cpp
 * @brief Catalog operations and Strategy-based filtering.
 */
#include "recipe_manager.h"
#include <stdexcept>

namespace mealplanner {

	void RecipeManager::addRecipe(const Recipe& new_recipe) {
		if (findRecipeByName(new_recipe.getRecipeName()).has_value()) {
			throw std::invalid_argument("Рецепт с таким названием уже существует.");
		}
		recipes.push_back(new_recipe);
	}

	const std::vector<Recipe>& RecipeManager::getRecipes() const { return recipes; }

	std::vector<Recipe> RecipeManager::findRecipes(const RecipeFilter& filter) const {
		std::vector<Recipe> found;
        // virtual dispatch selects the caller's filtering algorithm
		for (const Recipe& recipe : recipes) {
			if (filter.matches(recipe)) {
				found.push_back(recipe);
			}
		}
		return found;
	}

	std::optional<Recipe> RecipeManager::findRecipeByName(const std::string& name) const {
		for (const Recipe& recipe : recipes) {
			if (recipe.getRecipeName() == name) {
				return recipe;
			}
		}

		return std::nullopt;
	}

	bool RecipeManager::removeRecipeByName(const std::string& name) {
		for (auto it = recipes.begin(); it != recipes.end(); ++it) {
			if (it->getRecipeName() == name) {
				recipes.erase(it);
				return true;
			}
		}

		return false;
	}

	bool RecipeManager::updateRecipeByName(const std::string& name, const Recipe& updated_recipe) {
		if (name != updated_recipe.getRecipeName() && findRecipeByName(updated_recipe.getRecipeName()).has_value()) {
			return false;
		}
		for (Recipe& recipe : recipes) {
			if (recipe.getRecipeName() == name) {
				recipe = updated_recipe;
				return true;
			}
		}

		return false;
	}

}
