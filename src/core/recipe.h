#pragma once
/** @file recipe.h
 * @brief Recipe data and meal categories.
 */

#include "ingredient.h"
#include <string>
#include <vector>

/** @brief Contains the recipe catalog, meal planning, storage and user interface. */
namespace mealplanner {

	/** @brief Groups recipes by their usual meal. */
	enum class RecipeCategory {
		Unspecified, ///< No category selected.
		Breakfast,   ///< Breakfast recipe.
		Lunch,       ///< Lunch recipe.
		Dinner,      ///< Dinner recipe.
		Snack        ///< Snack recipe.
	};
	/** @brief Returns the Russian label for a category.
	 * @throws std::invalid_argument If the category is outside the enum range.
	 */
	std::string getCategoryName(RecipeCategory category);

	/** @brief Stores a recipe, its ingredients and cooking instructions. */
	class Recipe {
	private:
		std::string recipe_name;
		std::string recipe_instruction;
		std::vector<Ingredient> recipe_ingredients;
		RecipeCategory category;
		int portions;
	public:
		/** @brief Creates a recipe; ingredients can be added afterwards.
		 * @param new_recipe_name Non-blank catalog name.
		 * @param new_recipe_instruction Non-blank cooking instructions.
		 * @param new_category Recipe category, including Unspecified.
		 * @param new_portions Number of portions; zero means unspecified.
		 * @throws std::invalid_argument If text, category or portions are invalid.
		 */
		Recipe(const std::string& new_recipe_name, const std::string& new_recipe_instruction,
			RecipeCategory new_category = RecipeCategory::Unspecified,
			int new_portions = 0);
		/** @brief Adds a copy of an already validated ingredient. */
		void addIngredient(const Ingredient& new_recipe_ingredient);

		/** @brief Returns the catalog name. */
		const std::string& getRecipeName() const;
		/** @brief Returns the cooking instructions. */
		const std::string& getRecipeInstruction() const;
		/** @brief Returns ingredients in their original order. */
		const std::vector<Ingredient>& getRecipeIngredients() const;
		/** @brief Returns the meal category. */
		RecipeCategory getCategory() const;
		/** @brief Returns the number of portions, or zero when unspecified. */
		int getPortions() const;
	};

}
