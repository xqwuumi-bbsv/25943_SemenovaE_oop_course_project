#include <iostream>
#include "data_storage.h"
#include <stdexcept>
#include <filesystem>
#ifdef _WIN32
#include <windows.h>
#endif
#include "ingredient.h"
#include "recipe.h"
#include "recipe_manager.h"
#include "meal.h"
#include "day_plan.h"
#include "meal_plan.h"

namespace {
	void demonstrateSearch(const mealplanner::RecipeManager& manager) {
		mealplanner::NameRecipeFilter by_name("салат");
		mealplanner::IngredientRecipeFilter by_ingredient("Молоко");
		const mealplanner::RecipeFilter* filters[] = { &by_name, &by_ingredient };

		std::cout << std::endl << "Поиск рецептов (с учётом регистра):" << std::endl;
		for (const mealplanner::RecipeFilter* filter : filters) {
			std::cout << filter->getDescription() << std::endl;
			const auto found = manager.findRecipes(*filter);
			if (found.empty()) {
				std::cout << "Совпадений нет." << std::endl;
			}
			for (const auto& recipe : found) {
				std::cout << "- " << recipe.getRecipeName() << std::endl;
			}
		}
		std::cout << std::endl;
	}
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif
	try {
		if (argc != 1 && (argc != 3 ||
			(std::string(argv[1]) != "--load" && std::string(argv[1]) != "--save"))) {
			throw std::invalid_argument("Запуск: main.exe [--save файл | --load файл]");
		}
		const std::string filename = argc == 3 ? argv[2] : "mealplanner.txt";
		const bool load_requested = argc == 3 && std::string(argv[1]) == "--load";
		if (load_requested || (argc == 1 && std::filesystem::exists(filename))) {
			mealplanner::RecipeManager loaded_manager;
			mealplanner::MealPLan loaded_plan;
			mealplanner::loadData(filename, loaded_manager, loaded_plan);
			std::cout << "Данные загружены. Рецептов: " << loaded_manager.getRecipes().size() << ", дней: " << loaded_plan.getDays().size() << std::endl;
			for (const auto& recipe : loaded_manager.getRecipes()) {
				std::cout << "Рецепт: " << recipe.getRecipeName() << std::endl;
				for (const auto& ingredient : recipe.getRecipeIngredients()) {
					std::cout << "- " << ingredient.getIngredientName() << ": " << ingredient.getIngredientAmount() << ' ' << ingredient.getMeasurementUnit() << std::endl;
				}
				std::cout << recipe.getRecipeInstruction() << std::endl;
			}
			for (const auto& day : loaded_plan.getDays()) {
				std::cout << "День: " << day.getDate() << std::endl;
				for (const auto& meal : day.getMeals()) {
					std::cout << "- " << meal.getRecipe().getRecipeName() << std::endl;
				}
			}
			demonstrateSearch(loaded_manager);
			return 0;
		}

		// Омлет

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

		// Салат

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
		demonstrateSearch(manager);

		// План на 2 дня

		mealplanner::DayPlan first_day("2026-12-11");

		first_day.addMeal(
			mealplanner::Meal(mealplanner::MealType::Breakfast, omelet)
		);

		first_day.addMeal(
			mealplanner::Meal(mealplanner::MealType::Lunch, salad)
		);

		mealplanner::DayPlan second_day("2026-12-12");

		second_day.addMeal(
			mealplanner::Meal(mealplanner::MealType::Breakfast, omelet)
		);

		second_day.addMeal(
			mealplanner::Meal(mealplanner::MealType::Dinner, salad)
		);

		mealplanner::MealPLan plan;
		plan.addDay(first_day);
		plan.addDay(second_day);

		bool added_again = plan.addDay(first_day);
		if (added_again) {
			std::cout << "Повторное добавление: день добавлен" << std::endl;
		}
		else {
			std::cout << "Повторное добавление: дата уже есть в плане" << std::endl;
		}
		std::cout << "Количество дней: " << plan.getDays().size() << std::endl;
		std::cout << std::endl;

		std::cout << "План питания:" << std::endl;

		for (const mealplanner::DayPlan day : plan.getDays()) {
			std::cout << std::endl;
			std::cout << "Дата: " << day.getDate() << std::endl;

			for (const mealplanner::Meal& meal : day.getMeals()) {
				switch (meal.getMealType()) {
				case mealplanner::MealType::Breakfast:
					std::cout << "Завтрак";
					break;
				case mealplanner::MealType::Lunch:
					std::cout << "Обед";
					break;
				case mealplanner::MealType::Dinner:
					std::cout << "Ужин";
					break;
				case mealplanner::MealType::Snack:
					std::cout << "Перекус";
					break;
				}

				std::cout << ": " << meal.getRecipe().getRecipeName() << std::endl;
			}
		}

		std::cout << std::endl;

		// Поиск дня

		std::optional<mealplanner::DayPlan> found_day = plan.findDayByDate("2026-12-20");

		if (found_day.has_value()) {
			std::cout << "Поиск дня: найден " << found_day.value().getDate() << std::endl;
			std::cout << "Количество приемов пищи: " << found_day.value().getMeals().size() << std::endl;
		}
		else {
			std::cout << "Поиск дня: дата не найдена" << std::endl;
		}

		std::cout << std::endl;

		// Удаление дня

		bool day_removed = plan.removeDayByDate("2026-12-11");

		if (day_removed) {
			std::cout << "Удаление дня: день удален" << std::endl;
		}
		else {
			std::cout << "Удаление дня: дата не найдена" << std::endl;
		}

		bool day_removed_again = plan.removeDayByDate("2026-12-11");

		if (day_removed_again) {
			std::cout << "Повторное удаление дня: день удален" << std::endl;
		}
		else {
			std::cout << "Повторное удаление дня: дата не найдена" << std::endl;
		}

		std::cout << "Количество дней после удаления: " << plan.getDays().size() << std::endl;

		std::cout << "Оставшиеся даты:" << std::endl;

		for (const mealplanner::DayPlan& day : plan.getDays()) {
			std::cout << day.getDate() << std::endl;
		}

		std::cout << std::endl;

		// Изменение меню на день

		mealplanner::DayPlan updated_day("2026-12-12");

		updated_day.addMeal(
			mealplanner::Meal(mealplanner::MealType::Breakfast, omelet)
		);

		updated_day.addMeal(
			mealplanner::Meal(mealplanner::MealType::Lunch, salad)
		);

		bool day_updated = plan.updateDayByDate("2026-12-12", updated_day);

		if (day_updated) {
			std::cout << "Изменение дня: меню обновлено" << std::endl;
		}
		else {
			std::cout << "Изменение дня: день не найден или даты не совпадают" << std::endl;
		}

		std::optional<mealplanner::DayPlan> updated_result = plan.findDayByDate("2026-12-12");

		if (updated_result.has_value()) {
			std::cout << "Меню на " << updated_result.value().getDate() << std::endl;

			for (const mealplanner::Meal& meal : updated_result.value().getMeals()) {
				switch (meal.getMealType()) {
				case mealplanner::MealType::Breakfast:
					std::cout << "Завтрак";
					break;
				case mealplanner::MealType::Lunch:
					std::cout << "Обед";
					break;
				case mealplanner::MealType::Dinner:
					std::cout << "Ужин";
					break;
				case mealplanner::MealType::Snack:
					std::cout << "Перекус";
					break;
				}

				std::cout << ": " << meal.getRecipe().getRecipeName() << std::endl;
			}
		}

		std::cout << std::endl;

		// Даты совпадают, но такого дня нет в плане
		mealplanner::DayPlan missing_day("2026-12-20");

		bool missing_updated = plan.updateDayByDate("2026-12-20", missing_day);

		// День есть в плане, но дата нового объекта отличается
		mealplanner::DayPlan different_date_day("2026-12-21");

		bool different_date_updated = plan.updateDayByDate("2026-12-12", different_date_day);

		std::cout << std::boolalpha;

		std::cout << "Обновление отсутствующего дня: " << missing_updated << std::endl;
		std::cout << "Обновление с другой датой: " << different_date_updated << std::endl;
		std::cout << "Количество дней: " << plan.getDays().size() << std::endl;
		std::optional<mealplanner::DayPlan> unchanged_day = plan.findDayByDate("2026-12-12");

		if (unchanged_day.has_value()) {
			std::cout << "Меню на " << unchanged_day.value().getDate() << std::endl;

			for (const mealplanner::Meal& meal : unchanged_day.value().getMeals()) {
				switch (meal.getMealType()) {
				case mealplanner::MealType::Breakfast:
					std::cout << "Завтрак";
					break;
				case mealplanner::MealType::Lunch:
					std::cout << "Обед";
					break;
				case mealplanner::MealType::Dinner:
					std::cout << "Ужин";
					break;
				case mealplanner::MealType::Snack:
					std::cout << "Перекус";
					break;
				}

				std::cout << ": " << meal.getRecipe().getRecipeName() << std::endl;
			}
		}
		else {
			std::cout << "Ошибка: прежний день не найден" << std::endl;
		}

		std::cout << std::noboolalpha << std::endl;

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

		mealplanner::saveData(filename, manager, plan);
		std::cout << "Данные сохранены." << std::endl;

		return 0;

	}

	catch (const std::exception& error) {
		std::cerr << "Ошибка: " << error.what() << std::endl;
		return 1;
	}
}
