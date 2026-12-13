#pragma once
/** @file meal_plan.h
 * @brief A collection of uniquely dated daily menus.
 */

#include "day_plan.h"
#include <vector>
#include <optional>
#include <string>

namespace mealplanner {

	/** @brief Stores daily plans without duplicate dates. */
	class MealPLan {
	private:
		std::vector<DayPlan> days;
	public:
		/** @brief Adds a day; returns false if its date is already present. */
		bool addDay(const DayPlan& new_day);

		/** @brief Returns daily plans in insertion order. */
		const std::vector<DayPlan>& getDays() const;

		/** @brief Returns a day copy, or no value if the date is absent. */
		std::optional<DayPlan> findDayByDate(const std::string& date) const;

		/** @brief Removes a day; returns false if the date is absent. */
		bool removeDayByDate(const std::string& date);

		/** @brief Replaces a day without changing its date.
		 * @return False if the date is absent or differs from the replacement date.
		 */
		bool updateDayByDate(const std::string& date, const DayPlan& updated_day);
	};

}
