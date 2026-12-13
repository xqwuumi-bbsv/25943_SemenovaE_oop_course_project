#include "ingredient.h"
#include "recipe_manager.h"
#include "meal_plan.h"
#include "initial_data.h"
#include <gtest/gtest.h>
#include <limits>
#include <memory>
#include <stdexcept>

namespace mealplanner::tests {

    namespace {
        Recipe porridge() {
            Recipe recipe("Каша", "1. Вскипятите молоко.\n2. Всыпьте крупу и сварите.", RecipeCategory::Breakfast, 2);
            recipe.addIngredient(Ingredient("Молоко", 300, "мл"));
            recipe.addIngredient(Ingredient("Крупа", 50, "г"));
            return recipe;
        }
    }

    TEST(IngredientTests, RejectsInvalidNameUnitAndAmount) {
        EXPECT_THROW(Ingredient(" \t", 1, "г"), std::invalid_argument);
        EXPECT_THROW(Ingredient("Соль", 1, " "), std::invalid_argument);
        for (double value : {0.0, -1.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()}) {
            EXPECT_THROW(Ingredient("Соль", value, "г"), std::invalid_argument);
        }
    }

    TEST(IngredientTests, AllowsUnspecifiedAmountOnlyWithExplanation) {
        const Ingredient salt("Соль", "по вкусу");
        EXPECT_FALSE(salt.getIngredientAmount().has_value());
        EXPECT_EQ(salt.getFormattedAmount(), "по вкусу");
        EXPECT_THROW(Ingredient("Соль", "\t"), std::invalid_argument);
        EXPECT_THROW(Ingredient("", "по вкусу"), std::invalid_argument);
    }

    TEST(IngredientTests, FormatsFractionsDecimalsAndNotes) {
        EXPECT_EQ(Ingredient("Соль", 1.0 / 3, "ч. л.").getFormattedAmount(), "1/3 ч. л.");
        EXPECT_EQ(Ingredient("Сахар", 2.5, "ст. л.", "по желанию").getFormattedAmount(), "2 1/2 ст. л. (по желанию)");
        EXPECT_EQ(Ingredient("Уксус", 0.25, "ч. л.").getFormattedAmount(), "1/4 ч. л.");
        EXPECT_EQ(Ingredient("Крупа", 1.2, "кг").getFormattedAmount(), "1,2 кг");
        EXPECT_EQ(Ingredient("Вода", 200, "мл").getFormattedAmount(), "200 мл");
    }

    TEST(RecipeTests, RejectsBlankFieldsInvalidCategoryAndNegativePortions) {
        EXPECT_THROW(Recipe(" ", "Приготовьте блюдо."), std::invalid_argument);
        EXPECT_THROW(Recipe("Суп", "\r\n\t"), std::invalid_argument);
        EXPECT_THROW(Recipe("Суп", "Сварите.", static_cast<RecipeCategory>(5)), std::invalid_argument);
        EXPECT_THROW(Recipe("Суп", "Сварите.", RecipeCategory::Lunch, -1), std::invalid_argument);
        EXPECT_NO_THROW(Recipe("Суп", "Сварите.", RecipeCategory::Lunch, 0));
    }

    TEST(RecipeManagerTests, AddsFindsUpdatesAndRemovesRecipe) {
        RecipeManager manager;
        manager.addRecipe(porridge());
        ASSERT_TRUE(manager.findRecipeByName("Каша").has_value());
        EXPECT_FALSE(manager.findRecipeByName("Суп").has_value());
        Recipe updated("Каша с ягодами", "Добавьте ягоды.", RecipeCategory::Breakfast, 3);
        EXPECT_TRUE(manager.updateRecipeByName("Каша", updated));
        EXPECT_FALSE(manager.findRecipeByName("Каша").has_value());
        const auto found = manager.findRecipeByName("Каша с ягодами");
        ASSERT_TRUE(found.has_value());
        EXPECT_EQ(found->getPortions(), 3);
        EXPECT_EQ(found->getRecipeInstruction(), "Добавьте ягоды.");
        EXPECT_TRUE(manager.removeRecipeByName("Каша с ягодами"));
        EXPECT_FALSE(manager.removeRecipeByName("Каша с ягодами"));
        EXPECT_TRUE(manager.getRecipes().empty());
    }

    TEST(RecipeManagerTests, RejectsDuplicateAndRenameCollisionWithoutChangingCatalog) {
        RecipeManager manager;
        manager.addRecipe(porridge());
        const Recipe soup("Суп", "Сварите овощи.", RecipeCategory::Lunch, 4);
        manager.addRecipe(soup);
        EXPECT_THROW(manager.addRecipe(porridge()), std::invalid_argument);
        EXPECT_FALSE(manager.updateRecipeByName("Каша", soup));
        EXPECT_FALSE(manager.updateRecipeByName("Нет рецепта", soup));
        ASSERT_EQ(manager.getRecipes().size(), 2u);
        EXPECT_EQ(manager.findRecipeByName("Каша")->getRecipeInstruction(), porridge().getRecipeInstruction());
    }

    TEST(RecipeFilterTests, AppliesDifferentStrategiesThroughBaseInterface) {
        RecipeManager manager;
        manager.addRecipe(porridge());
        manager.addRecipe(Recipe("Суп", "Сварите овощи.", RecipeCategory::Lunch, 4));
        std::vector<std::unique_ptr<RecipeFilter>> filters;
        filters.push_back(std::make_unique<NameRecipeFilter>("аш"));
        filters.push_back(std::make_unique<IngredientRecipeFilter>("Молоко"));
        filters.push_back(std::make_unique<CategoryRecipeFilter>(RecipeCategory::Breakfast));
        for (const auto& filter : filters) {
            const auto result = manager.findRecipes(*filter);
            ASSERT_EQ(result.size(), 1u);
            EXPECT_EQ(result[0].getRecipeName(), "Каша");
        }
        EXPECT_TRUE(manager.findRecipes(NameRecipeFilter("каша")).empty());
        EXPECT_TRUE(manager.findRecipes(IngredientRecipeFilter("Рыба")).empty());
    }

    TEST(RecipeFilterTests, RejectsBlankQueriesAndUnknownCategory) {
        EXPECT_THROW(NameRecipeFilter(" \t"), std::invalid_argument);
        EXPECT_THROW(IngredientRecipeFilter(""), std::invalid_argument);
        EXPECT_THROW(CategoryRecipeFilter(static_cast<RecipeCategory>(-1)), std::invalid_argument);
    }

    class ValidDateTests : public testing::TestWithParam<const char*> {};
    TEST_P(ValidDateTests, AcceptsExistingDate) {
        EXPECT_NO_THROW(DayPlan{GetParam()});
    }
    INSTANTIATE_TEST_SUITE_P(Calendar, ValidDateTests, testing::Values("2026-01-01", "2026-12-31", "2024-02-29", "2000-02-29", "0001-01-01"));

    class InvalidDateTests : public testing::TestWithParam<const char*> {};
    TEST_P(InvalidDateTests, RejectsIncorrectDate) {
        EXPECT_THROW(DayPlan{GetParam()}, std::invalid_argument);
    }
    INSTANTIATE_TEST_SUITE_P(Calendar, InvalidDateTests, testing::Values(
        "", "2026-2-01", "13.12.2026", "2026-02-29", "1900-02-29", "2026-04-31",
        "2026-00-01", "2026-13-01", "2026-12-00", "0000-01-01", "abcd-12-13"));

    TEST(MealPlanTests, AddsUpdatesFindsAndRemovesDaysWithoutDuplicates) {
        MealPLan plan;
        DayPlan first("2026-12-14");
        first.addMeal(Meal(MealType::Breakfast, porridge()));
        EXPECT_TRUE(plan.addDay(first));
        EXPECT_FALSE(plan.addDay(first));
        EXPECT_TRUE(plan.addDay(DayPlan("2026-12-15")));
        ASSERT_EQ(plan.getDays().size(), 2u);
        EXPECT_FALSE(plan.findDayByDate("2026-12-16").has_value());
        DayPlan updated("2026-12-14");
        updated.addMeal(Meal(MealType::Dinner, porridge()));
        EXPECT_TRUE(plan.updateDayByDate("2026-12-14", updated));
        const auto day = plan.findDayByDate("2026-12-14");
        ASSERT_TRUE(day.has_value());
        ASSERT_EQ(day->getMeals().size(), 1u);
        EXPECT_EQ(day->getMeals()[0].getMealType(), MealType::Dinner);
        EXPECT_TRUE(plan.removeDayByDate("2026-12-14"));
        EXPECT_FALSE(plan.removeDayByDate("2026-12-14"));
        ASSERT_EQ(plan.getDays().size(), 1u);
        EXPECT_EQ(plan.getDays()[0].getDate(), "2026-12-15");
    }

    TEST(MealPlanTests, FailedUpdateKeepsExistingDay) {
        MealPLan plan;
        DayPlan original("2026-12-14");
        original.addMeal(Meal(MealType::Breakfast, porridge()));
        ASSERT_TRUE(plan.addDay(original));
        EXPECT_FALSE(plan.updateDayByDate("2026-12-14", DayPlan("2026-12-15")));
        EXPECT_FALSE(plan.updateDayByDate("2026-12-16", DayPlan("2026-12-16")));
        ASSERT_EQ(plan.getDays().size(), 1u);
        EXPECT_EQ(plan.getDays()[0].getMeals().size(), 1u);
    }

    TEST(MealTests, KeepsRecipeSnapshotAfterCatalogChanges) {
        RecipeManager manager;
        manager.addRecipe(porridge());
        const Meal meal(MealType::Breakfast, *manager.findRecipeByName("Каша"));
        ASSERT_TRUE(manager.removeRecipeByName("Каша"));
        EXPECT_EQ(meal.getRecipe().getRecipeName(), "Каша");
        EXPECT_EQ(meal.getRecipe().getRecipeIngredients().size(), 2u);
        EXPECT_THROW(Meal(static_cast<MealType>(4), porridge()), std::invalid_argument);
    }

    TEST(InitialCatalogTests, StartsWithThreeRecipesInEachCategoryAndUniqueNames) {
        const auto catalog = createInitialCatalog();
        ASSERT_EQ(catalog.getRecipes().size(), 12u);
        for (auto category : {RecipeCategory::Breakfast, RecipeCategory::Lunch, RecipeCategory::Dinner, RecipeCategory::Snack}) {
            EXPECT_EQ(catalog.findRecipes(CategoryRecipeFilter(category)).size(), 3u);
        }
        for (const auto& recipe : catalog.getRecipes()) {
            EXPECT_FALSE(recipe.getRecipeIngredients().empty());
            EXPECT_FALSE(recipe.getRecipeInstruction().empty());
            EXPECT_EQ(catalog.findRecipes(NameRecipeFilter(recipe.getRecipeName())).size(), 1u);
        }
    }

} 