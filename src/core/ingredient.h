#pragma once
/** @file ingredient.h
 * @brief Ingredient values, optional quantities and readable formatting.
 */

#include <string>
#include <optional>

namespace mealplanner {

	/** @brief Stores a measured ingredient or a note such as "to taste". */
	class Ingredient {
	private:
		std::string ingredient_name;
		std::optional<double> ingredient_amount;
		std::string measurement_unit;
		std::string amount_note;
	public:
		/** @brief Creates a measured ingredient.
		 * @param new_ingredient_name Non-blank ingredient name.
		 * @param new_ingredient_amount Finite quantity greater than zero.
		 * @param new_measurement_unit Non-blank measurement unit.
		 * @param new_amount_note Optional serving or preparation note.
		 * @throws std::invalid_argument If a required field is invalid.
		 */
		Ingredient(const std::string& new_ingredient_name, double new_ingredient_amount,
			const std::string& new_measurement_unit, const std::string& new_amount_note = "");
		/** @brief Creates an ingredient without a numeric quantity.
		 * @param new_ingredient_name Non-blank ingredient name.
		 * @param new_amount_note Non-blank explanation of the quantity.
		 * @throws std::invalid_argument If either value is blank.
		 */
		Ingredient(const std::string& new_ingredient_name, const std::string& new_amount_note);

		/** @brief Returns the ingredient name. */
		const std::string& getIngredientName() const;
		/** @brief Returns the quantity, or no value for an unmeasured ingredient. */
		std::optional<double> getIngredientAmount() const;
		/** @brief Returns the optional quantity explanation. */
		const std::string& getAmountNote() const;
		/** @brief Returns the unit, which is empty for an unmeasured ingredient. */
		const std::string& getMeasurementUnit() const;
		/** @brief Formats common fractions, the unit and the optional note for display. */
		std::string getFormattedAmount() const;
	};

}
