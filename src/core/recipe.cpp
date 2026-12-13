/** @file recipe.cpp
 * @brief Recipe validation and category labels.
 */
#include "recipe.h"
#include "validation.h"
#include <stdexcept>

namespace mealplanner {

	Recipe::Recipe(const std::string& new_recipe_name, const std::string& new_recipe_instruction,
		RecipeCategory new_category, int new_portions) :
		recipe_name(new_recipe_name), recipe_instruction(new_recipe_instruction),
		category(new_category), portions(new_portions) {
		if (category < RecipeCategory::Unspecified || category > RecipeCategory::Snack || portions < 0) {
			throw std::invalid_argument("Некорректная категория или число порций.");
		}

		if (isBlank(recipe_name)) {
			throw std::invalid_argument("Название рецепта не должно быть пустым.");
		}

		if (isBlank(recipe_instruction)) {
			throw std::invalid_argument("Инструкция приготовления не должна быть пустой.");
		}
	}
	void Recipe::addIngredient(const Ingredient& new_recipe_ingredient) {
		recipe_ingredients.push_back(new_recipe_ingredient);
	}

	const std::string& Recipe::getRecipeName() const { return recipe_name; }
	const std::string& Recipe::getRecipeInstruction() const { return recipe_instruction; }
	const std::vector<Ingredient>& Recipe::getRecipeIngredients() const { return recipe_ingredients; }
	RecipeCategory Recipe::getCategory() const { return category; }
	int Recipe::getPortions() const { return portions; }

	std::string getCategoryName(RecipeCategory category) {
		switch (category) {
		case RecipeCategory::Unspecified: return "Без категории";
		case RecipeCategory::Breakfast: return "Завтрак";
		case RecipeCategory::Lunch: return "Обед";
		case RecipeCategory::Dinner: return "Ужин";
		case RecipeCategory::Snack: return "Перекус";
		}
		throw std::invalid_argument("Неизвестная категория рецепта.");
	}

}
