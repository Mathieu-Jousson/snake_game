cmake_minimum_required(VERSION 3.29)
project(SnakeProject)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_PREFIX_PATH C:/libs/SDL2)

# Recherche de SDL2
find_package(SDL2 REQUIRED)

add_executable(SnakeProject src/main.cpp)

# Utilisation de la cible moderne SDL2::SDL2, qui inclut automatiquement les répertoires headers et les libs
target_link_libraries(SnakeProject PRIVATE SDL2::SDL2main SDL2::SDL2)