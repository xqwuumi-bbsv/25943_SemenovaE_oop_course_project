/** @file meal.cpp
 * @brief Planned meals retain their own recipe copies.
 */
#include "meal.h"
#include <stdexcept>

namespace mealplanner {

	Meal::Meal(MealType new_meal_type, const Recipe& new_recipe) :
		meal_type(new_meal_type), recipe(new_recipe) {
		if (meal_type < MealType::Breakfast || meal_type > MealType::Snack) {
			throw std::invalid_argument("Неизвестный тип приёма пищи.");
		}
	}

	MealType Meal::getMealType() const { return meal_type; }

	const Recipe& Meal::getRecipe() const { return recipe; }

}
