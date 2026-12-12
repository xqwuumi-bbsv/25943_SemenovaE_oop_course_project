#pragma once

#include "recipe.h"

namespace mealplanner {
	
	enum class MealType {
		Breakfast,
		Lunch,
		Dinner,
		Snack
	};

	class Meal {
	private:
		MealType meal_type;
		Recipe recipe;
	public:
		Meal(MealType new_meal_type, const Recipe& new_recipe);

		MealType getMealType() const;
		const Recipe& getRecipe() const;
	};

}