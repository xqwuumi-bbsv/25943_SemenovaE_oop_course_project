#include "day_plan.h"

namespace mealplanner {

	DayPlan::DayPlan(const std::string& new_date) :
		date(new_date) {
	};

	void DayPlan::addMeal(const Meal& new_meal) {
		meals.push_back(new_meal);
	}

	const std::string DayPlan::getDate() const { return date; }
	const std::vector<Meal>& DayPlan::getMeals() const { return meals; }

}