#pragma once

#include "recipe.h"
#include "recipe_filter.h"
#include <vector>
#include <optional>

namespace mealplanner {

	class RecipeManager {
	private:
		std::vector<Recipe> recipes;
	public:
		void addRecipe(const Recipe& new_recipe);

		const std::vector<Recipe>& getRecipes() const;

		std::optional<Recipe> findRecipeByName(const std::string& name) const;

		std::vector<Recipe> findRecipes(const RecipeFilter& filter) const;

		bool removeRecipeByName(const std::string& name);

		bool updateRecipeByName(const std::string& name, const Recipe& updated_recipe);
	};

}
