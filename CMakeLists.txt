cmake_minimum_required(VERSION 3.20)
project(battlecity CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(raylib)

add_executable(battlecity
    src/main.cpp
    src/Game.cpp
    src/Tank.cpp
    src/Map.cpp
    src/Bullet.cpp
    src/Menu.cpp
    src/Enemy.cpp
    src/Sprites.cpp
)

target_link_libraries(battlecity PRIVATE raylib)

add_custom_command(TARGET battlecity POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:battlecity>/assets
)
