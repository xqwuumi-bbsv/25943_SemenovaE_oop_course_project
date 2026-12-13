#pragma once
/** @file day_plan.h
 * @brief Meals assigned to one calendar date.
 */

#include "meal.h"
#include <string>
#include <vector>

namespace mealplanner {

	/** @brief Holds meals for a valid date in YYYY-MM-DD format. */
	class DayPlan {
	private:
		std::string date;
		std::vector<Meal> meals;
	public:
		/** @brief Sets the date; throws std::invalid_argument for an invalid date. */
		explicit DayPlan(const std::string& new_date);

		/** @brief Appends a meal; several dishes of the same type are allowed. */
		void addMeal(const Meal& new_meal);

		/** @brief Returns the ISO-formatted date. */
		const std::string getDate() const;
		/** @brief Returns meals in insertion order. */
		const std::vector<Meal>& getMeals() const;
	};

}
