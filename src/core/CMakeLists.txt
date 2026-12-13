add_library(mealplanner_core STATIC
    ingredient.h ingredient.cpp
    recipe.h recipe.cpp
    recipe_filter.h recipe_filter.cpp
    recipe_manager.h recipe_manager.cpp
    meal.h meal.cpp
    day_plan.h day_plan.cpp
    meal_plan.h meal_plan.cpp
    validation.h validation.cpp
    data_storage.h data_storage.cpp
    initial_data.h initial_data.cpp
)

target_include_directories(mealplanner_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
if(MSVC)
    target_compile_options(mealplanner_core PRIVATE /utf-8 /W4 /permissive- /Zc:__cplusplus)
endif()
