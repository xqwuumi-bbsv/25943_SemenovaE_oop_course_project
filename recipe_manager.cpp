#include "recipe_manager.h"

namespace mealplanner {

	void RecipeManager::addRecipe(const Recipe& new_recipe) {
		recipes.push_back(new_recipe);
	}

	const std::vector<Recipe>& RecipeManager::getRecipes() const { return recipes; }

	std::optional<Recipe> RecipeManager::findRecipeByName(const std::string& name) const {
		for (const Recipe& recipe : recipes) {
			if (recipe.getRecipeName() == name) {
				return recipe;
			}
		}

		return std::nullopt;
	}

}