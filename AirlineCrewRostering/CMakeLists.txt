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

# -------------------------------------------------
# C++ Standard
# -------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# -------------------------------------------------
# Directories
# -------------------------------------------------
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(INC_DIR ${CMAKE_SOURCE_DIR}/include)
set(DATA_DIR ${CMAKE_SOURCE_DIR}/data)

# -------------------------------------------------
# External Libraries
# -------------------------------------------------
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

# -------------------------------------------------
# Source Files
# -------------------------------------------------
file(GLOB_RECURSE SOURCES
        ${SRC_DIR}/*.cpp
)

# data_structures template olduğu için cpp'ler build'e girmeyecek
list(FILTER SOURCES EXCLUDE REGEX ".*/data_structures/.*\\.cpp$")
list(FILTER SOURCES EXCLUDE REGEX ".*main\\.cpp$")

# Ana executable
add_executable(${PROJECT_NAME}
        ${SRC_DIR}/main.cpp
        ${SOURCES}
        frontend/ui.cpp
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
        ${INC_DIR}
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
        nlohmann_json::nlohmann_json
        ftxui::screen
        ftxui::dom
        ftxui::component
)

# Run target
add_custom_target(run
        COMMAND $<TARGET_FILE:${PROJECT_NAME}> ${DATA_DIR}/input_default.json
        DEPENDS ${PROJECT_NAME}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Program input file ile calistiriliyor"
)

# =================================================
# Test executable
# =================================================

add_executable(run_tests
        tests/test_main.cpp
        tests/unit/test_dynamic_map.cpp
        tests/unit/test_dynamic_array.cpp
        tests/unit/test_linked_list.cpp
        tests/edge_cases/test_edge_case_empty.cpp
        tests/edge_cases/test_edge_case_noqualified.cpp
        tests/edge_cases/test_edge_case_overlap.cpp
        tests/integration/test_integration_default.cpp
        src/core/Validation.cpp
)

target_include_directories(run_tests PRIVATE include)

target_link_libraries(run_tests PRIVATE
        nlohmann_json::nlohmann_json
)
# =================================================
# Frontend
# =================================================
add_executable(frontend
        frontend/ui.cpp
        src/core/Validation.cpp
)

target_include_directories(frontend PRIVATE include)
target_link_libraries(frontend PRIVATE
        nlohmann_json::nlohmann_json
        ftxui::screen
        ftxui::dom
        ftxui::component
)


