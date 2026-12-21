cmake_minimum_required(VERSION 3.15)

set(CURRENT_TASK_NAME "lw8")
project(${CURRENT_TASK_NAME})

FetchContent_Declare(
  SFML
  GIT_REPOSITORY https://github.com/SFML/SFML.git
  GIT_TAG 3.0.2
)

FetchContent_MakeAvailable(SFML)


file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
        src/*.h
)

add_executable("${CURRENT_TASK_NAME}_main" ${PROJECT_SOURCES} main.cpp)

target_link_libraries("${CURRENT_TASK_NAME}_main" PRIVATE sfml-graphics sfml-window sfml-system)
