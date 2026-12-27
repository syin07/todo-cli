cmake_minimum_required(VERSION 3.20)
project(todo LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(todo src/main.cc src/todo_list.cc src/log.cc src/todo_log.cc)

target_compile_options(todo PRIVATE -Wall -Wextra)
