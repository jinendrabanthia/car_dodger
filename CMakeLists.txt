cmake_minimum_required(VERSION 3.16)
project(RoadRush LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Fetch SFML 2.6 automatically ----
include(FetchContent)
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        2.6.2
    GIT_SHALLOW    TRUE
)
# Disable building SFML examples, docs, and audio/network modules we don't need
set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SFML)

# ---- Our game target ----
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/GameObject.cpp
    src/Car.cpp
    src/PlayerCar.cpp
    src/ObstacleCar.cpp
    src/TextureManager.cpp
    src/ParticleSystem.cpp
)

add_executable(RoadRush ${SOURCES})

target_include_directories(RoadRush PRIVATE include)
target_link_libraries(RoadRush PRIVATE sfml-graphics sfml-window sfml-system)

# ---- Copy assets to build directory ----
add_custom_command(
    TARGET RoadRush POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:RoadRush>/assets"
    COMMENT "Copying assets to build directory"
)

# Windows: copy SFML DLLs next to executable
if(WIN32)
    add_custom_command(
        TARGET RoadRush POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:sfml-graphics>
            $<TARGET_FILE:sfml-window>
            $<TARGET_FILE:sfml-system>
            $<TARGET_FILE_DIR:RoadRush>
        COMMENT "Copying SFML DLLs"
    )
endif()
