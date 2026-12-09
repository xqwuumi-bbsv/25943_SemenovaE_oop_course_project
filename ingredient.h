#pragma once

#include <string>

namespace mealplanner {

	class Ingredient {
	private:
		std::string ingredient_name;
		double ingredient_amount;
		std::string measurement_unit;
	public:
		Ingredient(const std::string& new_ingredient_name, double new_ingredient_amount, const std::string& new_measurement_unit);

		const std::string& getIngredientName() const;
		double getIngredientAmount() const;
		const std::string& getMeasurementUnit() const;
	};

}