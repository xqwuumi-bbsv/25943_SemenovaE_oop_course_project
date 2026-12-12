#pragma once

#include "day_plan.h"
#include <vector>
#include <optional>
#include <string>

namespace mealplanner {

	class MealPLan {
	private:
		std::vector<DayPlan> days;
	public:
		bool addDay(const DayPlan& new_day);

		const std::vector<DayPlan>& getDays() const;

		std::optional<DayPlan> findDayByDate(const std::string& date) const;

		bool removeDayByDate(const std::string& date);

		bool updateDayByDate(const std::string& date, const DayPlan& updated_day);
	};

}