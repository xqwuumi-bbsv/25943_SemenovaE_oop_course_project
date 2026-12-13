include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(mealplanner_tests model_tests.cpp storage_tests.cpp)
target_link_libraries(mealplanner_tests PRIVATE mealplanner_core GTest::gtest_main)
if(MSVC)
    target_compile_options(mealplanner_tests PRIVATE /utf-8 /W4 /permissive- /Zc:__cplusplus)
endif()

include(GoogleTest)
gtest_discover_tests(mealplanner_tests)
