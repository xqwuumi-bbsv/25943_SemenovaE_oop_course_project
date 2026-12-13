/** @file recipe_filter.cpp
 * @brief Concrete search strategies with case-sensitive matching.
 */
#include "recipe_filter.h"
#include "validation.h"
#include <stdexcept>

namespace mealplanner {

	CategoryRecipeFilter::CategoryRecipeFilter(RecipeCategory new_category) : category(new_category) {
		getCategoryName(category);
	}

	bool CategoryRecipeFilter::matches(const Recipe& recipe) const {
		return recipe.getCategory() == category;
	}

	std::string CategoryRecipeFilter::getDescription() const {
		return "Категория: " + getCategoryName(category);
	}

	NameRecipeFilter::NameRecipeFilter(const std::string& new_query) : query(new_query) {
		if (isBlank(query)) {
			throw std::invalid_argument("Поисковый запрос не должен быть пустым.");
		}
	}

	bool NameRecipeFilter::matches(const Recipe& recipe) const {
		return recipe.getRecipeName().find(query) != std::string::npos;
	}

	std::string NameRecipeFilter::getDescription() const {
		return "Поиск по названию: " + query;
	}

	IngredientRecipeFilter::IngredientRecipeFilter(const std::string& new_query) : query(new_query) {
		if (isBlank(query)) {
			throw std::invalid_argument("Поисковый запрос не должен быть пустым.");
		}
	}

	bool IngredientRecipeFilter::matches(const Recipe& recipe) const {
		for (const Ingredient& ingredient : recipe.getRecipeIngredients()) {
			if (ingredient.getIngredientName().find(query) != std::string::npos) {
				return true;
			}
		}
		return false;
	}

	std::string IngredientRecipeFilter::getDescription() const {
		return "Поиск по ингредиенту: " + query;
	}

}
