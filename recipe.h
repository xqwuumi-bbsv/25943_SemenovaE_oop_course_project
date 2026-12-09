#pragma once

#include "ingredient.h"
#include <string>
#include <vector>

namespace mealplanner {

	class Recipe {
	private:
		std::string recipe_name;
		std::string recipe_instruction;
		std::vector<Ingredient> recipe_ingredients;
	public:
		Recipe(const std::string& new_recipe_name, const std::string& new_recipe_instruction);
		void addIngredient(const Ingredient& new_recipe_ingredient);

		const std::string& getRecipeName() const;
		const std::string& getRecipeInstruction() const;
		const std::vector<Ingredient>& getRecipeIngredients() const;
	};

}