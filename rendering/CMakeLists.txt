cmake_minimum_required(VERSION 3.20)
project(CellSystemRenderingFrontend VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find optional vcpkg packages for frontend visualization
find_package(glfw3 CONFIG QUIET)
find_package(glad CONFIG QUIET)
find_package(glm CONFIG QUIET)

# Include Paths
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/framework
    ${CMAKE_CURRENT_SOURCE_DIR}/../core
    ${CMAKE_CURRENT_SOURCE_DIR}/../ear
    ${CMAKE_CURRENT_SOURCE_DIR}/../movement
)

# Macro for configuring rendering demonstration targets
macro(add_render_demo TARGET_NAME SOURCE_FILE)
    add_executable(${TARGET_NAME} ${SOURCE_FILE})
    target_compile_definitions(${TARGET_NAME} PRIVATE
        NOMINMAX
        WIN32_LEAN_AND_MEAN
    )
    if (TARGET glfw)
        target_link_libraries(${TARGET_NAME} PRIVATE glfw)
    endif()
    if (TARGET glad::glad)
        target_link_libraries(${TARGET_NAME} PRIVATE glad::glad)
    endif()
    if (TARGET glm::glm)
        target_link_libraries(${TARGET_NAME} PRIVATE glm::glm)
    endif()
    if (WIN32)
        target_link_libraries(${TARGET_NAME} PRIVATE opengl32)
    endif()
endmacro()

# 1. Main Render Application Driver
add_render_demo(cell_render_app render_driver.cpp)

# 2. Demonstration Drivers
add_render_demo(demo_render_soma_nucleus demonstrations/demo_render_soma_nucleus.cpp)
add_render_demo(demo_render_apical_stereocilia demonstrations/demo_render_apical_stereocilia.cpp)
add_render_demo(demo_render_uvz_membrane_viewer demonstrations/demo_render_uvz_membrane_viewer.cpp)
add_render_demo(demo_render_modular_pipeline demonstrations/demo_render_modular_pipeline.cpp)
