cmake_minimum_required(VERSION 3.14)
project(BitArrayProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включить тестирование ДО добавления поддиректории tests
enable_testing()

# Подключаем GoogleTest через FetchContent
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

# Библиотека BitArray
add_library(BitArray STATIC BitArray.cpp)
target_include_directories(BitArray PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Добавляем подпроект с тестами
add_subdirectory(tests)