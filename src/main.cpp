/** @file main.cpp
 * @brief Loads local data and selects GUI or command-line mode.
 */
#include "data_storage.h"
#include "initial_data.h"
#include "gui.h"
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#ifdef _WIN32
#include "gui_common.h"
#include <windows.h>
#endif

namespace mealplanner {

    namespace {
        void printRecipe(const mealplanner::Recipe& recipe) {
            std::cout << std::endl << "Рецепт: " << recipe.getRecipeName() << std::endl;
            std::cout << "Категория: " << mealplanner::getCategoryName(recipe.getCategory()) << std::endl;
            if (recipe.getPortions() > 0) {
                std::cout << "Порций: " << recipe.getPortions() << std::endl;
            } else {
                std::cout << "Количество порций не указано." << std::endl;
            }
            std::cout << "Ингредиенты:" << std::endl;
            for (const auto& ingredient : recipe.getRecipeIngredients()) {
                std::cout << "- " << ingredient.getIngredientName() << ": "
                    << ingredient.getFormattedAmount() << std::endl;
            }
            std::cout << "Приготовление:" << std::endl << recipe.getRecipeInstruction() << std::endl;
        }

        void printCatalog(const mealplanner::RecipeManager& manager) {
            for (auto category : {mealplanner::RecipeCategory::Breakfast, mealplanner::RecipeCategory::Lunch,
                mealplanner::RecipeCategory::Dinner, mealplanner::RecipeCategory::Snack,
                mealplanner::RecipeCategory::Unspecified}) {
                const auto recipes = manager.findRecipes(mealplanner::CategoryRecipeFilter(category));
                if (!recipes.empty()) {
                    std::cout << std::endl << "=== " << mealplanner::getCategoryName(category)
                        << ": " << recipes.size() << " ===" << std::endl;
                    for (const auto& recipe : recipes) {
                        printRecipe(recipe);
                    }
                }
            }
        }
    }

    /** @brief Handles UTF-8 arguments and returns a process exit code. */
    int runApplication(int argc, char* argv[]) {
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif
        try {
            const std::string command = argc > 1 ? argv[1] : "";
            if (argc != 1 && (argc != 3 ||
                (command != "--load" && command != "--save" && command != "--recipe"))) {
                throw std::invalid_argument("Запуск: main.exe [--load файл | --save файл | --recipe название]");
            }
            // standard build folders share the data file in the project root
            auto dataDirectory = std::filesystem::absolute(std::filesystem::u8path(argv[0])).parent_path();
            const auto directoryName = dataDirectory.filename();
            if (dataDirectory.parent_path().filename() == "build" &&
                (directoryName == "qt" || directoryName == "Debug" || directoryName == "Release" ||
                 directoryName == "RelWithDebInfo" || directoryName == "MinSizeRel")) {
                dataDirectory = dataDirectory.parent_path().parent_path();
            } else if (directoryName == "build") {
                dataDirectory = dataDirectory.parent_path();
            }
            const std::string filename = command == "--load" ? argv[2] : (dataDirectory / "mealplanner.txt").u8string();
            mealplanner::RecipeManager manager;
            mealplanner::MealPLan plan;
            if (command == "--load" || std::filesystem::exists(std::filesystem::u8path(filename))) {
                mealplanner::loadData(filename, manager, plan);
                std::cout << "Данные загружены. Рецептов: " << manager.getRecipes().size()
                    << ", дней: " << plan.getDays().size() << std::endl;
            } else {
                // a new installation starts with recipes but without planned days
                manager = mealplanner::createInitialCatalog();
                mealplanner::saveData(filename, manager, plan);
                std::cout << "Создан стартовый каталог: " << manager.getRecipes().size()
                    << " рецептов. План питания пуст." << std::endl;
            }
    #ifdef _WIN32
            if (argc == 1) {
                return mealplanner::runGui(manager, plan, filename);
            }
    #endif
            if (command == "--save") {
                mealplanner::saveData(argv[2], manager, plan);
                std::cout << "Данные сохранены." << std::endl;
            }
            if (command == "--recipe") {
                const auto recipe = manager.findRecipeByName(argv[2]);
                if (!recipe) {
                    throw std::invalid_argument("Рецепт с таким названием не найден.");
                }
                printRecipe(*recipe);
            } else {
                printCatalog(manager);
                std::cout << std::endl << "Дней в плане: " << plan.getDays().size() << std::endl;
                for (const auto& day : plan.getDays()) {
                    std::cout << day.getDate() << std::endl;
                    for (const auto& meal : day.getMeals()) {
                        std::cout << "- " << meal.getRecipe().getRecipeName() << std::endl;
                    }
                }
            }
            return 0;
        } catch (const std::exception& error) {
    #ifdef _WIN32
            if (argc == 1) {
                mealplanner::gui::error(nullptr, error);
                return 1;
            }
    #endif
            std::cerr << "Ошибка: " << error.what() << std::endl;
            return 1;
        }
    }

} 

#ifdef _WIN32
/** @brief Converts Windows UTF-16 arguments to the application's UTF-8 strings. */
int wmain(int argc, wchar_t* argv[]) {
    std::vector<std::string> arguments;
    for (int i = 0; i < argc; ++i) {
        const int length = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
            argv[i], -1, nullptr, 0, nullptr, nullptr);
        if (length == 0) {
            return 1;
        }
        std::string argument(length, '\0');
        if (WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, argv[i], -1,
            argument.data(), length, nullptr, nullptr) == 0) {
            return 1;
        }
        argument.pop_back();
        arguments.push_back(std::move(argument));
    }
    std::vector<char*> pointers;
    for (auto& argument : arguments) {
        pointers.push_back(argument.data());
    }
    return mealplanner::runApplication(argc, pointers.data());
}
#else
/** @brief Starts the application on systems with UTF-8 command-line arguments. */
int main(int argc, char* argv[]) {
    return mealplanner::runApplication(argc, argv);
}
#endif
