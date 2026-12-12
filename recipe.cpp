#include "recipe.h"
#include "validation.h"
#include <stdexcept>

namespace mealplanner {

	Recipe::Recipe(const std::string& new_recipe_name, const std::string& new_recipe_instruction) :
		recipe_name(new_recipe_name), recipe_instruction(new_recipe_instruction) {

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

}
