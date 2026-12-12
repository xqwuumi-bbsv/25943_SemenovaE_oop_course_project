#pragma once

#include "ingredient.h"
#include <string>
#include <vector>

namespace mealplanner {

	enum class RecipeCategory { Unspecified, Breakfast, Lunch, Dinner, Snack };
	std::string getCategoryName(RecipeCategory category);

	class Recipe {
	private:
		std::string recipe_name;
		std::string recipe_instruction;
		std::vector<Ingredient> recipe_ingredients;
		RecipeCategory category;
		int portions;
	public:
		Recipe(const std::string& new_recipe_name, const std::string& new_recipe_instruction,
			RecipeCategory new_category = RecipeCategory::Unspecified,
			int new_portions = 0);
		void addIngredient(const Ingredient& new_recipe_ingredient);

		const std::string& getRecipeName() const;
		const std::string& getRecipeInstruction() const;
		const std::vector<Ingredient>& getRecipeIngredients() const;
		RecipeCategory getCategory() const;
		int getPortions() const;
	};

}
