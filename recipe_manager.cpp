#include "recipe_manager.h"

namespace mealplanner {

	void RecipeManager::addRecipe(const Recipe& new_recipe) {
		recipes.push_back(new_recipe);
	}

	const std::vector<Recipe>& RecipeManager::getRecipes() const { return recipes; }

}