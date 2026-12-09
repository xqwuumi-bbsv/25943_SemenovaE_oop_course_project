#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cmath>

namespace mealplanner {

	class Ingredient {
	private:
		std::string ingredient_name;
		double ingredient_amount;
		std::string measurement_unit;
	public:
		Ingredient(const std::string& new_ingredient_name, double new_ingredient_amount, const std::string& new_measurement_unit) :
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

		const std::string& getIngredientName() const { return ingredient_name; }
		double getIngredientAmount() const { return ingredient_amount; }
		const std::string& getMeasurementUnit() const { return measurement_unit; }
	};

	class Recipe {
	private:
		std::string recipe_name;
		std::string recipe_instruction;
		std::vector<Ingredient> recipe_ingredients;
	public:
		Recipe(const std::string& new_recipe_name, const std::string& new_recipe_instruction) :
			recipe_name(new_recipe_name), recipe_instruction(new_recipe_instruction) {

			if (recipe_name.empty()) {
				throw std::invalid_argument("Название рецепта не должно быть пустым.");
			}

			if (recipe_instruction.empty()) {
				throw std::invalid_argument("Инструкция приготовления не должна быть пустой.");
			}
		}
		void addIngredient(const Ingredient& new_recipe_ingredient) {
			recipe_ingredients.push_back(new_recipe_ingredient);
		}

		const std::string& getRecipeName() const { return recipe_name; }
		const std::string& getRecipeInstruction() const { return recipe_instruction; }
		const std::vector<Ingredient>& getRecipeIngredients() const { return recipe_ingredients; }
	};

}

int main() {
	mealplanner::Ingredient egg("Яйцо куриное", 2, "шт.");
	mealplanner::Ingredient milk("Молоко", 100, "мл");
	mealplanner::Ingredient salt("Соль", 0.25, "ч. л.");
	mealplanner::Ingredient butter("Масло сливочное", 20, "г");

	mealplanner::Recipe omelet(
		"Омлет",
		"Разбейте яйца в глубокую миску, добавьте молоко и соль. "
		"Аккуратно перемешайте вилкой или венчиком до однородности. "
		"В разогретую на среднем огне сковороду с растопленным маслом влейте яичную смесь. "
		"Накройте крышкой и жарьте 3-4 минуты на маленьком огне до полной готовности."
	);

	omelet.addIngredient(egg);
	omelet.addIngredient(milk);
	omelet.addIngredient(salt);
	omelet.addIngredient(butter);

	std::cout << "Рецепт: " << omelet.getRecipeName() << std::endl;
	std::cout << "Ингредиенты:" << std::endl;
	for (const mealplanner::Ingredient& ingredient : omelet.getRecipeIngredients()) {
		std::cout << "- " << ingredient.getIngredientName() << ": " << ingredient.getIngredientAmount() << " " << ingredient.getMeasurementUnit() << std::endl;
	}
	std::cout << "Приготовление:" << std::endl;
	std::cout << omelet.getRecipeInstruction() << std::endl;

	return 0;
}