#pragma once

#include "recipe.h"
#include <vector>

namespace mealplanner {

	class RecipeManager {
	private:
		std::vector<Recipe> recipes;
	public:
		void addRecipe(const Recipe& new_recipe);

		const std::vector<Recipe>& getRecipes() const;
	};
}