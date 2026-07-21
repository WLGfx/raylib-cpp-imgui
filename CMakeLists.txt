cmake_minimum_required(VERSION 3.10)
project(raylib-imgui-projects)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Read the selected project from .current_project file
if(EXISTS "${CMAKE_SOURCE_DIR}/.current_project")
    file(READ "${CMAKE_SOURCE_DIR}/.current_project" SELECTED_PROJECT)
    string(STRIP "${SELECTED_PROJECT}" SELECTED_PROJECT)
    message(STATUS "Building project: ${SELECTED_PROJECT}")
else()
    message(FATAL_ERROR "No project selected. Use './switch-project <project_name>' to select a project.")
endif()

# Set project directory
set(PROJECT_DIR "${CMAKE_SOURCE_DIR}/projects/${SELECTED_PROJECT}")

# Check if project directory exists
if(NOT EXISTS "${PROJECT_DIR}")
    message(FATAL_ERROR "Project directory '${PROJECT_DIR}' does not exist.")
endif()

# Find raylib (system-installed) - required for raylib-cpp
find_package(PkgConfig REQUIRED)
pkg_check_modules(RAYLIB REQUIRED raylib)

# Find imgui (system-installed)
# imgui is installed but may not have pkg-config support
find_path(IMGUI_INCLUDE_DIR imgui.h PATHS /usr/include /usr/local/include)
find_library(IMGUI_LIBRARY imgui PATHS /usr/lib /usr/local/lib)

if(NOT IMGUI_INCLUDE_DIR OR NOT IMGUI_LIBRARY)
    message(FATAL_ERROR "imgui not found. Please install imgui development libraries.")
endif()

message(STATUS "Found imgui include: ${IMGUI_INCLUDE_DIR}")
message(STATUS "Found imgui library: ${IMGUI_LIBRARY}")

# Add bundled raylib-cpp
set(BUILD_RAYLIB_CPP_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(extra/raylib-cpp)

# rlImGui source files
set(RLIMGUI_DIR "${CMAKE_SOURCE_DIR}/extra/rlImGui")
set(RLIMGUI_SOURCES
    ${RLIMGUI_DIR}/rlImGui.cpp
)

# Collect project source files
file(GLOB PROJECT_SOURCES "${PROJECT_DIR}/*.cpp")

# Create executable
add_executable(${SELECTED_PROJECT} ${PROJECT_SOURCES} ${RLIMGUI_SOURCES})

# Include directories
target_include_directories(${SELECTED_PROJECT} PRIVATE
    ${PROJECT_DIR}
    ${RLIMGUI_DIR}
)

# Link libraries
target_include_directories(${SELECTED_PROJECT} PRIVATE ${RAYLIB_INCLUDE_DIRS})
target_link_libraries(${SELECTED_PROJECT} PRIVATE ${RAYLIB_LIBRARIES} raylib_cpp)

target_include_directories(${SELECTED_PROJECT} PRIVATE ${IMGUI_INCLUDE_DIR})
target_link_libraries(${SELECTED_PROJECT} PRIVATE ${IMGUI_LIBRARY})

# Set output directory
set_target_properties(${SELECTED_PROJECT} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build"
)
