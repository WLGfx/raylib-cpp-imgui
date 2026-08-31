# Project 2 CMakeLists.txt

# Collect source files
file(GLOB PROJECT_SOURCES 
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp" 
    "${CMAKE_CURRENT_SOURCE_DIR}/inc/*.cpp")

# rlImGui source files
set(RLIMGUI_DIR "${CMAKE_SOURCE_DIR}/extra/rlImGui")
set(RLIMGUI_SOURCES
    ${RLIMGUI_DIR}/rlImGui.cpp
)

# Create executable
add_executable(project2 ${PROJECT_SOURCES} ${RLIMGUI_SOURCES})

# Include directories
target_include_directories(project2 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    ${RLIMGUI_DIR}
)

# Link libraries
target_include_directories(project2 PRIVATE ${RAYLIB_INCLUDE_DIRS})
target_link_libraries(project2 PRIVATE ${RAYLIB_LIBRARIES} raylib_cpp)

target_include_directories(project2 PRIVATE ${IMGUI_INCLUDE_DIR})
target_link_libraries(project2 PRIVATE ${IMGUI_LIBRARY})

# Set output directory
set_target_properties(project2 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build"
)
