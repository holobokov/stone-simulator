cmake_minimum_required(VERSION 3.28)
project(CMakeSFMLProject LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(main src/main.cpp
        src/Display.cpp
        src/Display.h
        src/Menu.cpp
        src/Menu.h
        src/GameTile.h
        src/GameWorld.h
        src/GameWorld.cpp
        src/Structs.h
        src/character/NPC.cpp
        src/character/NPC.h
        src/character/Player.cpp
        src/character/Player.h
        src/character/Character.cpp
        src/character/Character.h
        src/character/Guard.cpp
        src/character/Guard.h
        src/constants/TilesConstants.h
        src/constants/Paths.h
        src/constants/CharacterConstants.h
        src/constants/MapConstants.h
        src/constants/DisplayConstants.h
        src/util/Concepts.h
)
target_compile_features(main PRIVATE cxx_std_20)
target_link_libraries(main PRIVATE SFML::Graphics)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)
