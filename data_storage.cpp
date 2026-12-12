#include "data_storage.h"
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace mealplanner {

    namespace {

        constexpr int max_count = 10000;

        void require(bool condition) {
            if (!condition) {
                throw std::runtime_error("Некорректный формат файла данных.");
            }
        }

        int readCount(std::istream& input) {
            int count = 0;
            require(static_cast<bool>(input >> count));
            require(count >= 0 && count <= max_count);
            return count;
        }

        std::string readText(std::istream& input) {
            input >> std::ws;
            require(input.peek() == '"');
            std::string text;
            require(static_cast<bool>(input >> std::quoted(text)));
            return text;
        }

        void writeRecipe(std::ostream& output, const Recipe& recipe) {
            output << std::quoted(recipe.getRecipeName()) << std::endl << std::quoted(recipe.getRecipeInstruction()) << std::endl << recipe.getRecipeIngredients().size() << std::endl;
            for (const Ingredient& ingredient : recipe.getRecipeIngredients()) {
                output << std::quoted(ingredient.getIngredientName()) << ' ' << ingredient.getIngredientAmount() << ' ' << std::quoted(ingredient.getMeasurementUnit()) << std::endl;
            }
        }

        Recipe readRecipe(std::istream& input) {
            const std::string name = readText(input);
            const std::string instruction = readText(input);
            Recipe recipe(name, instruction);
            const int count = readCount(input);
            for (int i = 0; i < count; ++i) {
                const std::string ingredient_name = readText(input);
                double amount = 0;
                require(static_cast<bool>(input >> amount));
                const std::string unit = readText(input);
                recipe.addIngredient(Ingredient(ingredient_name, amount, unit));
            }
            return recipe;
        }

        void checkRecipeSize(const Recipe& recipe) {
            if (recipe.getRecipeIngredients().size() > max_count) {
                throw std::runtime_error("Слишком много ингредиентов для сохранения.");
            }
        }
    }

    void saveData(const std::string& filename, const RecipeManager& manager, const MealPLan& plan) {
        if (manager.getRecipes().size() > max_count || plan.getDays().size() > max_count) {
            throw std::runtime_error("Слишком много данных для сохранения.");
        }
        for (const Recipe& recipe : manager.getRecipes()) {
            checkRecipeSize(recipe);
        }
        for (const DayPlan& day : plan.getDays()) {
            if (day.getMeals().size() > max_count) {
                throw std::runtime_error("Слишком много приёмов пищи для сохранения.");
            }
            for (const Meal& meal : day.getMeals()) {
                checkRecipeSize(meal.getRecipe());
            }
        }
        std::ostringstream output;
        output.imbue(std::locale::classic());
        output << std::setprecision(std::numeric_limits<double>::max_digits10);
        output << "MEALPLANNER 1" << std::endl << manager.getRecipes().size() << std::endl;
        for (const Recipe& recipe : manager.getRecipes()) {
            writeRecipe(output, recipe);
        }
        output << plan.getDays().size() << std::endl;
        for (const DayPlan& day : plan.getDays()) {
            output << std::quoted(day.getDate()) << std::endl << day.getMeals().size() << std::endl;
            for (const Meal& meal : day.getMeals()) {
                output << static_cast<int>(meal.getMealType()) << std::endl;
                writeRecipe(output, meal.getRecipe());
            }
        }
        const std::string data = output.str();
        if (data.size() > 16 * 1024 * 1024) {
            throw std::runtime_error("Размер файла данных не должен превышать 16 МБ.");
        }
        std::ofstream file(filename, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Не удалось открыть файл для записи.");
        }
        file << data;
        file.close();
        if (!file) {
            throw std::runtime_error("Не удалось полностью записать данные.");
        }
    }

    void loadData(const std::string& filename, RecipeManager& manager, MealPLan& plan) {
        std::ifstream input(filename, std::ios::binary | std::ios::ate);
        if (!input) {
            throw std::runtime_error("Не удалось открыть файл для чтения.");
        }
        const auto size = input.tellg();
        require(size >= 0 && size <= 16 * 1024 * 1024);
        input.seekg(0);
        input.imbue(std::locale::classic());
        std::string signature;
        int version = 0;
        require(static_cast<bool>(input >> signature >> version));
        require(signature == "MEALPLANNER" && version == 1);

        RecipeManager loaded_manager;
        MealPLan loaded_plan;
        const int recipe_count = readCount(input);
        for (int i = 0; i < recipe_count; ++i) {
            loaded_manager.addRecipe(readRecipe(input));
        }
        const int day_count = readCount(input);
        for (int i = 0; i < day_count; ++i) {
            DayPlan day(readText(input));
            const int meal_count = readCount(input);
            for (int j = 0; j < meal_count; ++j) {
                int type = 0;
                require(static_cast<bool>(input >> type));
                require(type >= static_cast<int>(MealType::Breakfast) &&
                        type <= static_cast<int>(MealType::Snack));
                day.addMeal(Meal(static_cast<MealType>(type), readRecipe(input)));
            }
            require(loaded_plan.addDay(day));
        }
        input >> std::ws;
        require(input.eof() && !input.bad());
        manager = std::move(loaded_manager);
        plan = std::move(loaded_plan);
    }
}
