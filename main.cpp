#include <iostream>
#include "ingredient.h"
#include "recipe.h"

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