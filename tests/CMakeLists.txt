# tests/CMakeLists.txt
enable_testing()

add_executable(test_bitarray test_bitarray.cpp)

target_link_libraries(test_bitarray
    PRIVATE
    BitArray
    GTest::gtest_main
)

# Автоматическое обнаружение тестов
include(GoogleTest)
gtest_discover_tests(test_bitarray)