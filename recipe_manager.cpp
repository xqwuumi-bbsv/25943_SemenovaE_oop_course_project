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
		for (Recipe& recipe : recipes) {
			if (recipe.getRecipeName() == name) {
				recipe = updated_recipe;
				return true;
			}
		}

		return false;
	}

}