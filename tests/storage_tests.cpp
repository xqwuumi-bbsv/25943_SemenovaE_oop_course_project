#include "data_storage.h"
#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <random>
#include <stdexcept>

namespace mealplanner::tests {

    namespace {
        class StorageTests : public testing::Test {
        protected:
            std::filesystem::path directory;
            std::string filename;

            void SetUp() override {
                // each test owns a temporary directory, separate from the user's saved menus
                std::random_device random;
                for (int attempt = 0; attempt < 10; ++attempt) {
                    const auto candidate = std::filesystem::temp_directory_path() /
                        ("mealplanner-tests-" + std::to_string(random()) + "-" + std::to_string(random()));
                    if (std::filesystem::create_directory(candidate)) {
                        directory = candidate;
                        filename = (directory / "data.txt").u8string();
                        return;
                    }
                }
                FAIL() << "Could not create an isolated test directory.";
            }
            void TearDown() override {
                if (!directory.empty()) {
                    std::error_code error;
                    std::filesystem::remove_all(directory, error);
                    EXPECT_FALSE(error) << error.message();
                }
            }
            void write(const std::string& data) {
                std::ofstream file(std::filesystem::u8path(filename), std::ios::binary);
                file << data;
                file.close();
                ASSERT_TRUE(file);
            }
        };

        void expectSameRecipe(const Recipe& actual, const Recipe& expected) {
            EXPECT_EQ(actual.getRecipeName(), expected.getRecipeName());
            EXPECT_EQ(actual.getRecipeInstruction(), expected.getRecipeInstruction());
            EXPECT_EQ(actual.getCategory(), expected.getCategory());
            EXPECT_EQ(actual.getPortions(), expected.getPortions());
            const auto& actualIngredients = actual.getRecipeIngredients();
            const auto& expectedIngredients = expected.getRecipeIngredients();
            ASSERT_EQ(actualIngredients.size(), expectedIngredients.size());
            for (size_t i = 0; i < actualIngredients.size(); ++i) {
                EXPECT_EQ(actualIngredients[i].getIngredientName(), expectedIngredients[i].getIngredientName());
                EXPECT_EQ(actualIngredients[i].getIngredientAmount(), expectedIngredients[i].getIngredientAmount());
                EXPECT_EQ(actualIngredients[i].getMeasurementUnit(), expectedIngredients[i].getMeasurementUnit());
                EXPECT_EQ(actualIngredients[i].getAmountNote(), expectedIngredients[i].getAmountNote());
            }
        }

        TEST_F(StorageTests, SavesAndLoadsEmptyCatalogAndPlan) {
            saveData(filename, RecipeManager{}, MealPLan{});
            RecipeManager manager;
            manager.addRecipe(Recipe("Старый рецепт", "Приготовьте."));
            MealPLan plan;
            plan.addDay(DayPlan("2026-12-01"));
            loadData(filename, manager, plan);
            EXPECT_TRUE(manager.getRecipes().empty());
            EXPECT_TRUE(plan.getDays().empty());
        }

        TEST_F(StorageTests, RestoresAllRecipeFieldsAndIndependentMealSnapshots) {
            Recipe original("Каша \"Домашняя\"", "1. Нагрейте молоко.\n2. Добавьте крупу.\\Перемешайте.", RecipeCategory::Breakfast, 2);
            original.addIngredient(Ingredient("Молоко", 123.45678901234567, "мл", "тёплое"));
            original.addIngredient(Ingredient("Соль", "по вкусу"));
            original.addIngredient(Ingredient("Сахар", 1.0 / 3, "ч. л."));
            RecipeManager manager;
            manager.addRecipe(original);
            MealPLan plan;
            DayPlan first("2026-12-14");
            for (auto type : {MealType::Breakfast, MealType::Lunch, MealType::Dinner, MealType::Snack}) {
                first.addMeal(Meal(type, original));
            }
            ASSERT_TRUE(plan.addDay(first));
            ASSERT_TRUE(plan.addDay(DayPlan("2026-12-15")));
            Recipe updated("Каша \"Домашняя\"", "Новая инструкция.", RecipeCategory::Snack, 0);
            ASSERT_TRUE(manager.updateRecipeByName(original.getRecipeName(), updated));
            saveData(filename, manager, plan);
            RecipeManager loadedManager;
            MealPLan loadedPlan;
            loadData(filename, loadedManager, loadedPlan);
            ASSERT_EQ(loadedManager.getRecipes().size(), 1u);
            expectSameRecipe(loadedManager.getRecipes()[0], updated);
            ASSERT_EQ(loadedPlan.getDays().size(), 2u);
            const auto day = loadedPlan.findDayByDate("2026-12-14");
            ASSERT_TRUE(day.has_value());
            ASSERT_EQ(day->getMeals().size(), 4u);
            for (size_t i = 0; i < day->getMeals().size(); ++i) {
                EXPECT_EQ(day->getMeals()[i].getMealType(), static_cast<MealType>(i));
                expectSameRecipe(day->getMeals()[i].getRecipe(), original);
            }
            const auto emptyDay = loadedPlan.findDayByDate("2026-12-15");
            ASSERT_TRUE(emptyDay.has_value());
            EXPECT_TRUE(emptyDay->getMeals().empty());
        }

        TEST_F(StorageTests, LoadingReplacesExistingDataInsteadOfAppending) {
            RecipeManager saved;
            saved.addRecipe(Recipe("Суп", "Сварите овощи.", RecipeCategory::Lunch, 4));
            MealPLan savedPlan;
            savedPlan.addDay(DayPlan("2026-12-15"));
            saveData(filename, saved, savedPlan);
            RecipeManager manager;
            manager.addRecipe(Recipe("Каша", "Сварите крупу."));
            MealPLan plan;
            plan.addDay(DayPlan("2026-12-14"));
            loadData(filename, manager, plan);
            ASSERT_EQ(manager.getRecipes().size(), 1u);
            EXPECT_EQ(manager.getRecipes()[0].getRecipeName(), "Суп");
            ASSERT_EQ(plan.getDays().size(), 1u);
            EXPECT_EQ(plan.getDays()[0].getDate(), "2026-12-15");
        }

        TEST_F(StorageTests, RejectsMalformedFilesWithoutReplacingCurrentData) {
            RecipeManager manager;
            manager.addRecipe(Recipe("Каша", "Сварите крупу."));
            MealPLan plan;
            plan.addDay(DayPlan("2026-12-14"));
            const std::vector<std::string> invalidFiles = {
                "",
                "WRONG 3\n0\n0",
                "MEALPLANNER 99\n0\n0",
                "MEALPLANNER 3\n-1",
                "MEALPLANNER 3\n10001",
                "MEALPLANNER 3\n1\n\"Оборванный рецепт\"",
                "MEALPLANNER 3\n1\n\"Суп\"\n\"Сварите.\"\n5 1\n0\n0",
                "MEALPLANNER 3\n1\n\"Суп\"\n\"Сварите.\"\n2 -1\n0\n0",
                "MEALPLANNER 3\n1\n\"Суп\"\n\"Сварите.\"\n2 1\n1\n\"Соль\" 1 -1 \"г\" \"\"\n0",
                "MEALPLANNER 3\n1\n\"Суп\"\n\"Сварите.\"\n2 1\n1\n\"Соль\" 2",
                "MEALPLANNER 3\n0\n1\n\"2026-02-29\"\n0",
                "MEALPLANNER 3\n0\n1\n\"2026-12-14\"\n1\n4",
                "MEALPLANNER 3\n0\n2\n\"2026-12-14\"\n0\n\"2026-12-14\"\n0",
                "MEALPLANNER 3\n2\n\"Суп\"\n\"Сварите.\"\n2 1\n0\n\"Суп\"\n\"Сварите.\"\n2 1\n0\n0",
                "MEALPLANNER 3\n0\n0\nUNEXPECTED"
            };
            for (size_t i = 0; i < invalidFiles.size(); ++i) {
                SCOPED_TRACE(i);
                write(invalidFiles[i]);
                EXPECT_THROW(loadData(filename, manager, plan), std::exception);
                ASSERT_EQ(manager.getRecipes().size(), 1u);
                EXPECT_EQ(manager.getRecipes()[0].getRecipeName(), "Каша");
                ASSERT_EQ(plan.getDays().size(), 1u);
                EXPECT_EQ(plan.getDays()[0].getDate(), "2026-12-14");
            }
        }

        TEST_F(StorageTests, ReportsMissingInputAndUnwritableDestination) {
            RecipeManager manager;
            MealPLan plan;
            EXPECT_THROW(loadData(filename, manager, plan), std::runtime_error);
            const auto missingDirectory = (directory / "missing" / "data.txt").u8string();
            EXPECT_THROW(saveData(missingDirectory, manager, plan), std::runtime_error);
            EXPECT_THROW(saveData(directory.u8string(), manager, plan), std::runtime_error);
        }

        TEST_F(StorageTests, LoadsVersionOneWithDefaultCategoryAndPortions) {
            write("MEALPLANNER 1\n1\n\"Суп\"\n\"Сварите.\"\n1\n\"Вода\" 500 \"мл\"\n0");
            RecipeManager manager;
            MealPLan plan;
            loadData(filename, manager, plan);
            ASSERT_EQ(manager.getRecipes().size(), 1u);
            const auto& recipe = manager.getRecipes()[0];
            EXPECT_EQ(recipe.getCategory(), RecipeCategory::Unspecified);
            EXPECT_EQ(recipe.getPortions(), 0);
            ASSERT_EQ(recipe.getRecipeIngredients().size(), 1u);
            EXPECT_EQ(recipe.getRecipeIngredients()[0].getIngredientAmount(), 500.0);
            EXPECT_TRUE(plan.getDays().empty());
        }

        TEST_F(StorageTests, LoadsVersionTwoAndDiscardsOldSourceField) {
            write("MEALPLANNER 2\n1\n\"Суп\"\n\"Сварите.\"\n2 4\n\"Старый источник\"\n1\n\"Соль\" 0 \"по вкусу\"\n0");
            RecipeManager manager;
            MealPLan plan;
            loadData(filename, manager, plan);
            ASSERT_EQ(manager.getRecipes().size(), 1u);
            const auto& recipe = manager.getRecipes()[0];
            EXPECT_EQ(recipe.getCategory(), RecipeCategory::Lunch);
            EXPECT_EQ(recipe.getPortions(), 4);
            ASSERT_EQ(recipe.getRecipeIngredients().size(), 1u);
            EXPECT_EQ(recipe.getRecipeIngredients()[0].getFormattedAmount(), "по вкусу");
        }
    }

}
