cmake_minimum_required(VERSION 3.10)
project(oopa CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(include)

set(SOURCES
    main.cpp
    src/position.cpp
    src/cell.cpp
    src/entity.cpp
    src/player.cpp
    src/enemy.cpp
    src/chase_strategy.cpp
    src/field.cpp
    src/logic.cpp
    src/console_renderer.cpp
    src/console_input_handler.cpp
    src/game.cpp
    src/single_spawner.cpp
    src/hand.cpp
    src/spell_factory.cpp
    src/area_damage_spell.cpp
    src/direct_damage_spell.cpp
    src/move_action_command.cpp
    src/cast_spell_action.cpp
    src/end_game_command.cpp
    src/save_command.cpp
    src/file_save_load.cpp
    src/game_start.cpp
)

add_executable(oopa ${SOURCES})