#pragma once
/** @file meal.h
 * @brief A planned meal with an independent recipe snapshot.
 */

#include "recipe.h"

namespace mealplanner {
	
	/** @brief Identifies a meal within a day. */
	enum class MealType {
		Breakfast,
		Lunch,
		Dinner,
		Snack
	};

	/** @brief Keeps a recipe copy so catalog edits do not change saved menus. */
	class Meal {
	private:
		MealType meal_type;
		Recipe recipe;
	public:
		/** @brief Copies the recipe into the chosen meal type.
		 * @throws std::invalid_argument If the meal type is outside the enum range.
		 */
		Meal(MealType new_meal_type, const Recipe& new_recipe);

		/** @brief Returns the meal type. */
		MealType getMealType() const;
		/** @brief Returns the stored recipe snapshot. */
		const Recipe& getRecipe() const;
	};

}
