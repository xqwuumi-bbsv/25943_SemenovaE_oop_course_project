/** @file day_plan.cpp
 * @brief A validated date and its ordered meals.
 */
#include "day_plan.h"
#include "validation.h"
#include <stdexcept>

namespace mealplanner {

	DayPlan::DayPlan(const std::string& new_date) :
		date(new_date) {
		if (!isValidDate(date)) {
			throw std::invalid_argument("Дата должна существовать и иметь формат ГГГГ-ММ-ДД.");
		}
	};

	void DayPlan::addMeal(const Meal& new_meal) {
		meals.push_back(new_meal);
	}

	const std::string DayPlan::getDate() const { return date; }
	const std::vector<Meal>& DayPlan::getMeals() const { return meals; }

}
