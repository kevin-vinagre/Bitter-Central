
cmake_minimum_required(VERSION 3.16)

project(install_recipes VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Exporta informações para o clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/ui")

find_package(yaml-cpp REQUIRED)

qt_add_executable(install_recipes
    src/main.cpp

    src/app/mainwindow.cpp
    src/app/mainwindow.h

    src/core/platform_detector.cpp
    src/core/platform_detector.h
    src/core/platform_info.h

    src/features/recipes/models/recipe.h
    src/features/recipes/services/recipe_loader.h
    src/features/recipes/services/recipe_loader.cpp

    src/features/recipes/repositories/recipe_repository.h
    src/features/recipes/repositories/recipe_repository.cpp

    src/features/catalog/services/category_service.h
    src/features/catalog/services/category_service.cpp

    src/features/catalog/widgets/recipe_card.h
    src/features/catalog/widgets/recipe_card.cpp
    
    ui/mainwindow.ui
    
    resources/resources.qrc
)

target_include_directories(install_recipes
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(install_recipes
    PRIVATE 
            Qt6::Widgets
            yaml-cpp::yaml-cpp
)

set_target_properties(install_recipes PROPERTIES
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)

install(TARGETS install_recipes
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
