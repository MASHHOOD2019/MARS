cmake_minimum_required(VERSION 3.28)
project(MARS_PlanetExplorer VERSION 1.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Prefer the project's exact SFML release. If it is not installed, fetch the
# pinned official release at configure time; the built app runs fully offline.
find_package(SFML 3.1.0 EXACT COMPONENTS Graphics Window System QUIET)
if(NOT SFML_FOUND)
    include(FetchContent)
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(SFML)
endif()

add_executable(MARS
    Source/main.cpp
    Source/PlanetData.cpp
    Source/SFMLApplication.cpp
    Headers/PlanetData.h
    Headers/SFMLApplication.h
)
target_include_directories(MARS PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Headers)
target_link_libraries(MARS PRIVATE SFML::Graphics SFML::Window SFML::System)
target_compile_definitions(MARS PRIVATE MARS_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/Assets")

if(MSVC)
    target_compile_options(MARS PRIVATE /W4 /permissive-)
    target_compile_definitions(MARS PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
else()
    target_compile_options(MARS PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Keep copied assets beside the executable, including in Visual Studio builds.
add_custom_command(TARGET MARS POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/Assets $<TARGET_FILE_DIR:MARS>/Assets
    VERBATIM
)

include(CTest)
if(BUILD_TESTING)
    add_executable(MARS_DataTests Tests/planet_data_tests.cpp Source/PlanetData.cpp)
    target_include_directories(MARS_DataTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Headers)
    add_test(NAME MARS_DataTests COMMAND MARS_DataTests)
endif()

if(WIN32)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT MARS)
endif()
