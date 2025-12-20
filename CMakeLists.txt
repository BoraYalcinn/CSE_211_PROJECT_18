# =============================================
# CSE 211 - Data Structures Term Project
# CMake Build Configuration
# =============================================
# Group ID:     [Your Group ID]
# Problem:      [PROJ-18: Airline Crew Rostering]
# =============================================

cmake_minimum_required(VERSION 3.16)
project(CSE211_Project
    VERSION 1.0
    LANGUAGES CXX
    DESCRIPTION "CSE 211 Data Structures Tern Project"
)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(INC_DIR ${CMAKE_SOURCE_DIR}/include)
set(TEST_DIR ${CMAKE_SOURCE_DIR}/tests)
set(DATA_DIR ${CMAKE_SOURCE_DIR}/data)
#set(LIBS_DIR ${CMAKE_SOURCE_DIR}/libs) header only lib gerekirse
#set(SCRIPTS_DIR ${CMAKE_SOURCE_DIR}/scripts) pythonla generate etmek için olcak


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


file(GLOB_RECURSE SOURCES
    ${SRC_DIR}/*.cpp
)#buraya dönüp dosyaları tek tek en son yazabilirim .cpp olan
list(FILTER SOURCES EXCLUDE REGEX ".*main\\.cpp$")
set(MAIN_SOURCE ${SRC_DIR}/main.cpp)

add_executable(${PROJECT_NAME} ${MAIN_SOURCE} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${INC_DIR}
    ${LIBS_DIR}
)


target_link_libraries(${PROJECT_NAME} PRIVATE
    nlohmann_json::nlohmann_json
    ftxui::screen
    ftxui::dom
    ftxui::component
)

add_custom_target(run
    COMMAND $<TARGET_FILE:${PROJECT_NAME}> ${DATA_DIR}/input_default.json #değişicek bu data dosyası gelince
    DEPENDS ${PROJECT_NAME}
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Program veri dosyasi ile başlatiliyor"
)
