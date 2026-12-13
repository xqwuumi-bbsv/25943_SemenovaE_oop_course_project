/** @file meal_plan.cpp
 * @brief Daily menu lookup, replacement and removal.
 */
#include "meal_plan.h"

namespace mealplanner {

	bool MealPLan::addDay(const DayPlan& new_day) {
		for (const DayPlan& day : days) {
			if (day.getDate() == new_day.getDate()) {
				return false;
			}
		}

		days.push_back(new_day);
		return true;
	}

	const std::vector<DayPlan>& MealPLan::getDays() const { return days; }

	std::optional<DayPlan> MealPLan::findDayByDate(const std::string& date) const {
		for (const DayPlan& day : days) {
			if (day.getDate() == date) {
				return day;
			}
		}

		return std::nullopt;
	}

	bool MealPLan::removeDayByDate(const std::string& date) {
		for (auto it = days.begin(); it != days.end(); ++it) {
			if (it->getDate() == date) {
				days.erase(it);
				return true;
			}
		}

		return false;
	}

	bool MealPLan::updateDayByDate(const std::string& date, const DayPlan& updated_day) {
		if (updated_day.getDate() != date) {
			return false;
		}

		for (DayPlan& day : days) {
			if (day.getDate() == date) {
				day = updated_day;
				return true;
			}
		}

		return false;
	}

}
