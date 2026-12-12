#include "meal.h"

namespace mealplanner {

	Meal::Meal(MealType new_meal_type, const Recipe& new_recipe) :
		meal_type(new_meal_type), recipe(new_recipe) {
	}

	MealType Meal::getMealType() const { return meal_type; }

	const Recipe& Meal::getRecipe() const { return recipe; }

}