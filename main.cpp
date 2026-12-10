#include <iostream>
#include "ingredient.h"
#include "recipe.h"
#include "recipe_manager.h"

int main() {

	// Omelet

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

	// Salad

	mealplanner::Recipe salad(
		"Овощной салат",
		"Нарежьте овощи любым удобным для Вас способом. "
		"Смешайте в глубокой тарелке огурцы, помидоры и соль. "
		"Добавьте растительное масло и перемешайте."
	);

	salad.addIngredient(
		mealplanner::Ingredient("Огурец", 150, "г")
	);
	salad.addIngredient(
		mealplanner::Ingredient("Помидор", 200, "г")
	);
	salad.addIngredient(
		mealplanner::Ingredient("Соль", 0.25, "ч. л.")
	);
	salad.addIngredient(
		mealplanner::Ingredient("Масло растительное", 1, "ст. л.")
	);

	mealplanner::RecipeManager manager;
	manager.addRecipe(omelet);
	manager.addRecipe(salad);

	// Поиск рецепта

	std::optional<mealplanner::Recipe> found = manager.findRecipeByName("Суп");
	if (found.has_value()) {
		std::cout << "Поиск: рецепт найден: " << found.value().getRecipeName() << std::endl;
		std::cout << std::endl;
	}
	else {
		std::cout << "Поиск: рецепт не найден" << std::endl;
		std::cout << std::endl;
	}

	// Удаление рецепта

	bool removed = manager.removeRecipeByName("Омлет");
	if (removed) {
		std::cout << "Удаление: рецепт удален" << std::endl;
		std::cout << std::endl;
	}
	else {
		std::cout << "Удаление: рецепт не найден" << std::endl;
		std::cout << std::endl;
	}

	bool removed_again = manager.removeRecipeByName("Омлет");
	if (removed_again) {
		std::cout << "Повторное удаление: рецепт удален" << std::endl;
		std::cout << std::endl;
	}
	else {
		std::cout << "Повторное удаление: рецепт не найден" << std::endl;
		std::cout << std::endl;
	}

	// Изменение рецепта

	mealplanner::Recipe updated_salad(
		"Овощной салат, заправленный майонезом",
		"Нарежьте овощи любым удобным для Вас способом. "
		"Смешайте в глубокой тарелке огурцы, помидоры и соль. "
		"Добавьте майонез и перемешайте."
	);

	updated_salad.addIngredient(
		mealplanner::Ingredient("Огурец", 150, "г")
	);
	updated_salad.addIngredient(
		mealplanner::Ingredient("Помидор", 200, "г")
	);
	updated_salad.addIngredient(
		mealplanner::Ingredient("Соль", 0.25, "ч. л.")
	);
	updated_salad.addIngredient(
		mealplanner::Ingredient("Майонез", 2, "ст. л.")
	);

	bool updated = manager.updateRecipeByName(
		"Суп",
		updated_salad
	);
	if (updated) {
		std::cout << "Изменение: рецепт обновлен" << std::endl;
		std::cout << std::endl;
	}
	else {
		std::cout << "Изменение: рецепт не найден" << std::endl;
		std::cout << std::endl;
	}

	// Вывод

	for (const mealplanner::Recipe& recipe : manager.getRecipes()) {
		std::cout << "Рецепт: " << recipe.getRecipeName() << std::endl;
		std::cout << "Ингредиенты:" << std::endl;

		for (const mealplanner::Ingredient& ingredient : recipe.getRecipeIngredients()) {
			std::cout << "- " << ingredient.getIngredientName() << ": " << ingredient.getIngredientAmount() << " " << ingredient.getMeasurementUnit() << std::endl;
		}

		std::cout << "Приготовление:" << std::endl;
		std::cout << recipe.getRecipeInstruction() << std::endl;

		std::cout << std::endl;
	}
	
	return 0;
}