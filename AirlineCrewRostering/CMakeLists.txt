# ============================================================================
# CSE 211 - Data Structures Term Project
# PROJ-18: Airline Crew Rostering
# ============================================================================

cmake_minimum_required(VERSION 3.16)

project(CSE211_Project
        VERSION 1.0
        LANGUAGES CXX
        DESCRIPTION "CSE 211 Data Structures Term Project - Airline Crew Rostering"
)

# ============================================================================
# C++ Standard
# ============================================================================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ============================================================================
# Compiler Flags
# ============================================================================
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        add_compile_options(-g -O0)
    else()
        add_compile_options(-O2)
    endif()
endif()

# ============================================================================
# Directories
# ============================================================================
set(SRC_DIR     ${CMAKE_SOURCE_DIR}/src)
set(INC_DIR     ${CMAKE_SOURCE_DIR}/include)
set(FRONTEND_DIR ${CMAKE_SOURCE_DIR}/frontend)
set(TEST_DIR    ${CMAKE_SOURCE_DIR}/tests)
set(DATA_DIR    ${CMAKE_SOURCE_DIR}/data)
set(SCRIPTS_DIR ${CMAKE_SOURCE_DIR}/scripts)

# ============================================================================
# Dependencies
# ============================================================================
include(FetchContent)

# JSON
FetchContent_Declare(
        json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

# FTXUI (UI)
FetchContent_Declare(
        ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
        GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

# ============================================================================
# Core Library (Graph + Algorithm)
# ============================================================================
file(GLOB_RECURSE CORE_SOURCES
        ${SRC_DIR}/core/*.cpp
)

add_library(crew_core ${CORE_SOURCES}
        tests/unit/test_dynamic_array.cpp
        tests/unit/test_dynamic_map.cpp
        tests/integration/test_integration_default.cpp
        tests/unit/test_linked_list.cpp)

target_include_directories(crew_core PUBLIC
        ${INC_DIR}
)

target_link_libraries(crew_core PUBLIC
        nlohmann_json::nlohmann_json
)

# ============================================================================
# Main Executable (FTXUI Interactive UI)
# ============================================================================
add_executable(main
        ${SRC_DIR}/main.cpp
        ${FRONTEND_DIR}/ui.cpp

)

target_include_directories(main PRIVATE
        ${INC_DIR}
)

target_link_libraries(main PRIVATE
        crew_core
        ftxui::screen
        ftxui::dom
        ftxui::component
)

# ============================================================================
# Tests
# ============================================================================
enable_testing()

file(GLOB_RECURSE TEST_SOURCES
        ${TEST_DIR}/*.cpp
)

if(TEST_SOURCES)
    add_executable(tests ${TEST_SOURCES})

    target_include_directories(tests PRIVATE
            ${INC_DIR}
    )

    target_compile_definitions(tests PRIVATE TEST_MODE) # <- BURASI EKLENDİ

    target_link_libraries(tests PRIVATE
            crew_core
            nlohmann_json::nlohmann_json
    )

    add_test(NAME crew_tests COMMAND tests)
endif()


# ============================================================================
# Copy JSON files to build directory
# ============================================================================
file(GLOB JSON_FILES "${DATA_DIR}/*.json")

foreach(JSON_FILE ${JSON_FILES})
    add_custom_command(TARGET main POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:main>/data
    )
    add_custom_command(TARGET main POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${JSON_FILE} $<TARGET_FILE_DIR:main>/data
    )
endforeach()


foreach(JSON_FILE ${JSON_FILES})
    add_custom_command(TARGET tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:tests>/data
    )
    add_custom_command(TARGET tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${JSON_FILE} $<TARGET_FILE_DIR:tests>/data
    )
endforeach()


# ============================================================================
# Custom Targets
# ============================================================================
add_custom_target(run
        COMMAND main
        DEPENDS main
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Running Airline Crew Rostering UI..."
)

# ============================================================================
# Formatting
# ============================================================================
find_program(CLANG_FORMAT clang-format)
if(CLANG_FORMAT)
    file(GLOB_RECURSE ALL_SOURCE_FILES
            ${SRC_DIR}/*.cpp
            ${INC_DIR}/*.h
            ${FRONTEND_DIR}/*.cpp
            ${FRONTEND_DIR}/*.h
    )
    add_custom_target(format
            COMMAND ${CLANG_FORMAT} -i ${ALL_SOURCE_FILES}
            COMMENT "Formatting code..."
    )
endif()

# ============================================================================
# Valgrind
# ============================================================================
find_program(VALGRIND valgrind)
if(VALGRIND)
    add_custom_target(memcheck
            COMMAND ${VALGRIND}
            --leak-check=full
            --show-leak-kinds=all
            --track-origins=yes
            $<TARGET_FILE:main>
            DEPENDS main
            COMMENT "Running Valgrind..."
    )
endif()

# ============================================================================
# Submission Archive
# ============================================================================
set(GROUP_ID "GroupXX" CACHE STRING "Your group ID")
set(PROB_NUM "18" CACHE STRING "Problem number")

add_custom_target(submit
        COMMAND ${CMAKE_COMMAND} -E tar cf
        ${GROUP_ID}_${PROB_NUM}.zip --format=zip
        src include frontend tests data scripts
        CMakeLists.txt README.md
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Creating submission archive..."
)

# ============================================================================
# Summary
# ============================================================================
message(STATUS "")
message(STATUS "CSE 211 Airline Crew Rostering configured")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Compiler:   ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "")
message(STATUS "Commands:")
message(STATUS "  cmake -B build -DCMAKE_BUILD_TYPE=Debug")
message(STATUS "  cmake --build build")
message(STATUS "  cmake --build build --target run")
message(STATUS "  ctest --test-dir build")
message(STATUS "")
