# Project 3 CmakeLists.txt

# Source files
file(GLOB PROJECT_SOURCES 
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/inc/*.cpp")

# rlImGui source files
set(RLIMGUI_DIR "${CMAKE_SOURCE_DIR}/extra/rlImGui")
set(RLIMGUI_SOURCES
    ${RLIMGUI_DIR}/rlImGui.cpp
)

# Create executable
add_executable(project3 ${PROJECT_SOURCES} ${RLIMGUI_SOURCES})

# Include directories
target_include_directories(project3 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${RLIMGUI_DIR}
)

# Link libraries
target_include_directories(project3 PRIVATE ${RAYLIB_INCLUDE_DIRS})
target_link_libraries(project3 PRIVATE ${RAYLIB_LIBRARIES} raylib_cpp)

target_include_directories(project3 PRIVATE ${IMGUI_INCLUDE_DIR})
target_link_libraries(project3 PRIVATE ${IMGUI_LIBRARY})

# Set output directory
set_target_properties(project3 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build"
)
