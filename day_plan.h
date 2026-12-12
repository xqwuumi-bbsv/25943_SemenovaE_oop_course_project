#pragma once

#include "meal.h"
#include <string>
#include <vector>

namespace mealplanner {

	class DayPlan {
	private:
		std::string date;
		std::vector<Meal> meals;
	public:
		explicit DayPlan(const std::string& new_date);

		void addMeal(const Meal& new_meal);

		const std::string getDate() const;
		const std::vector<Meal>& getMeals() const;
	};

}