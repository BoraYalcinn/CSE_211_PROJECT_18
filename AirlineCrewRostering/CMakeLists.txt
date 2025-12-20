# =============================================
# CSE 211 - Data Structures Term Project
# PROJ-18: Airline Crew Rostering
# =============================================

cmake_minimum_required(VERSION 3.16)

project(CSE211_Project
    VERSION 1.0
    LANGUAGES CXX
    DESCRIPTION "CSE 211 Data Structures Term Project"
)

# ---------------------------------------------
# C++ Standard
# ---------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------
# Project Directories
# ---------------------------------------------
set(PROJECT_DIR ${CMAKE_SOURCE_DIR})
set(SRC_DIR     ${PROJECT_DIR}/src)
set(INC_DIR     ${PROJECT_DIR}/include)
set(DATA_DIR    ${PROJECT_DIR}/data)
set(TEST_DIR    ${PROJECT_DIR}/tests)

# ---------------------------------------------
# Dependencies
# ---------------------------------------------
include(FetchContent)

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
    GIT_TAG v5.0.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(json ftxui)

# ---------------------------------------------
# Sources
# ---------------------------------------------
file(GLOB_RECURSE SOURCES
    ${SRC_DIR}/*.cpp
)

list(FILTER SOURCES EXCLUDE REGEX ".*main\\.cpp$")
set(MAIN_SOURCE ${SRC_DIR}/main.cpp)

# ---------------------------------------------
# Executable
# ---------------------------------------------
add_executable(${PROJECT_NAME}
    ${MAIN_SOURCE}
    ${SOURCES}
)

# ---------------------------------------------
# Includes
# ---------------------------------------------
target_include_directories(${PROJECT_NAME} PRIVATE
    ${INC_DIR}
)

# ---------------------------------------------
# Link Libraries
# ---------------------------------------------
target_link_libraries(${PROJECT_NAME} PRIVATE
    nlohmann_json::nlohmann_json
    ftxui::screen
    ftxui::dom
    ftxui::component
)

# ---------------------------------------------
# Run Target
# ---------------------------------------------
add_custom_target(run
    COMMAND $<TARGET_FILE:${PROJECT_NAME}> ${DATA_DIR}/input_default.json
    DEPENDS ${PROJECT_NAME}
    WORKING_DIRECTORY ${PROJECT_DIR}
    COMMENT "Program veri dosyasi ile baslatiliyor"
)
