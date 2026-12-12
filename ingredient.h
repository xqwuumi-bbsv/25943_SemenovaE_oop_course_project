#pragma once

#include <string>
#include <optional>

namespace mealplanner {

	class Ingredient {
	private:
		std::string ingredient_name;
		std::optional<double> ingredient_amount;
		std::string measurement_unit;
		std::string amount_note;
	public:
		Ingredient(const std::string& new_ingredient_name, double new_ingredient_amount,
			const std::string& new_measurement_unit, const std::string& new_amount_note = "");
		Ingredient(const std::string& new_ingredient_name, const std::string& new_amount_note);

		const std::string& getIngredientName() const;
		std::optional<double> getIngredientAmount() const;
		const std::string& getAmountNote() const;
		const std::string& getMeasurementUnit() const;
		std::string getFormattedAmount() const;
	};

}
