cmake_minimum_required(VERSION 3.30)
project(SnakeGame VERSION 0.1.0 LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(raylib)

add_executable(${PROJECT_NAME} src/main.c)

target_link_libraries(${PROJECT_NAME} raylib)

if(EXISTS ${CMAKE_SOURCE_DIR}/resources)
    add_custom_target(copy_assets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        ${CMAKE_BINARY_DIR}/resources
        COMMENT "Copying resources to build directory"
    )
    add_dependencies(${PROJECT_NAME} copy_assets)
endif()
