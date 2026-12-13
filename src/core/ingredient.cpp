/** @file ingredient.cpp
 * @brief Validates ingredient quantities and formats them for display.
 */
#include "ingredient.h"
#include "validation.h"
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <locale>
#include <sstream>

namespace mealplanner {

	Ingredient::Ingredient(const std::string& new_ingredient_name, double new_ingredient_amount,
		const std::string& new_measurement_unit, const std::string& new_amount_note) :
		ingredient_name(new_ingredient_name), ingredient_amount(new_ingredient_amount),
		measurement_unit(new_measurement_unit), amount_note(new_amount_note) {

		if (isBlank(ingredient_name)) {
			throw std::invalid_argument("Название ингредиента не должно быть пустым.");
		}

		if (!std::isfinite(new_ingredient_amount) || new_ingredient_amount <= 0) {
			throw std::invalid_argument("Количество ингредиентов должно быть конечным числом больше нуля.");
		}

		if (isBlank(measurement_unit)) {
			throw std::invalid_argument("Единица измерения не должна быть пустой.");
		}
	}

	const std::string& Ingredient::getIngredientName() const { return ingredient_name; }
	Ingredient::Ingredient(const std::string& new_ingredient_name, const std::string& new_amount_note) :
		ingredient_name(new_ingredient_name), amount_note(new_amount_note) {
		if (isBlank(ingredient_name) || isBlank(amount_note)) {
			throw std::invalid_argument("Укажите название ингредиента и пояснение количества.");
		}
	}

	std::optional<double> Ingredient::getIngredientAmount() const { return ingredient_amount; }
	const std::string& Ingredient::getAmountNote() const { return amount_note; }
	const std::string& Ingredient::getMeasurementUnit() const { return measurement_unit; }

	std::string Ingredient::getFormattedAmount() const {
		if (!ingredient_amount) {
			return amount_note;
		}
		std::ostringstream output;
		output.imbue(std::locale::classic());
		output << std::setprecision(10);
		const double whole = std::floor(*ingredient_amount);
		const double part = *ingredient_amount - whole;
		bool fraction_found = false;
        // prefer familiar cooking fractions when the numeric value is close enough
		for (int denominator : {2, 3, 4, 8}) {
			for (int numerator = 1; numerator < denominator; ++numerator) {
				if (std::abs(part - static_cast<double>(numerator) / denominator) < 1e-9) {
					if (whole > 0) {
						output << whole << ' ';
					}
					output << numerator << '/' << denominator;
					fraction_found = true;
					break;
				}
			}
			if (fraction_found) {
				break;
			}
		}
		if (!fraction_found) {
			output << *ingredient_amount;
		}
		std::string number = output.str();
		std::replace(number.begin(), number.end(), '.', ',');
		std::string result = number + " " + measurement_unit;
		if (!amount_note.empty()) {
			result += " (" + amount_note + ")";
		}
		return result;
	}

}
