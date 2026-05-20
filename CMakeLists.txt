cmake_minimum_required(VERSION 3.10)

project(DungeonParcialSFML)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

find_package(SFML COMPONENTS graphics window audio system REQUIRED)

add_executable(DungeonGame
    src/main.cpp
    src/game.cpp
    src/room.cpp
    src/player.cpp
    src/enemy.cpp
    src/item.cpp
    src/projectile_system.cpp
    src/dynamic_maze.cpp
    src/light_system.cpp
    src/portal_system.cpp
    src/guardian_system.cpp
    src/boss_system.cpp
)

target_link_libraries(DungeonGame SFML::Graphics SFML::Window SFML::Audio SFML::System)
