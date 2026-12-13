add_subdirectory(core)

add_executable(mealplanner main.cpp)
set_target_properties(mealplanner PROPERTIES
    OUTPUT_NAME main
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
target_link_libraries(mealplanner PRIVATE mealplanner_core)

if(MSVC)
    target_compile_options(mealplanner PRIVATE /utf-8 /W4 /permissive- /Zc:__cplusplus)
endif()

if(WIN32)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    target_sources(mealplanner PRIVATE
        gui/gui.cpp
        gui/gui.h
        gui/gui_common.h
        gui/recipe_editor.cpp
        gui/recipe_editor.h
    )
    target_include_directories(mealplanner PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/gui")
    target_link_libraries(mealplanner PRIVATE Qt6::Widgets)

    get_target_property(qmake_executable Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(qt_bin_directory "${qmake_executable}" DIRECTORY)
    find_program(windeployqt_executable windeployqt HINTS "${qt_bin_directory}" REQUIRED)
    add_custom_command(TARGET mealplanner POST_BUILD
        COMMAND "${windeployqt_executable}" --no-translations --no-compiler-runtime
                "$<TARGET_FILE:mealplanner>"
        VERBATIM
    )
endif()
