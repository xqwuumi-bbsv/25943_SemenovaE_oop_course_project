#include "ingredient.h"
#include <stdexcept>
#include <cmath>

namespace mealplanner {

	Ingredient::Ingredient(const std::string& new_ingredient_name, double new_ingredient_amount, const std::string& new_measurement_unit) :
		ingredient_name(new_ingredient_name), ingredient_amount(new_ingredient_amount), measurement_unit(new_measurement_unit) {

		if (ingredient_name.empty()) {
			throw std::invalid_argument("Название ингредиента не должно быть пустым.");
		}

		if (!std::isfinite(ingredient_amount) || ingredient_amount <= 0) {
			throw std::invalid_argument("Количество ингредиентов должно быть конечным числом больше нуля.");
		}

		if (measurement_unit.empty()) {
			throw std::invalid_argument("Единица измерения не должна быть пустой.");
		}
	}

	const std::string& Ingredient::getIngredientName() const { return ingredient_name; }
	double Ingredient::getIngredientAmount() const { return ingredient_amount; }
	const std::string& Ingredient::getMeasurementUnit() const { return measurement_unit; }

}