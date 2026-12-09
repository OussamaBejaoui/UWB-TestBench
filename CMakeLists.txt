cmake_minimum_required(VERSION 3.16)
project(UWB_TestBench C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Werror)

# Notre code, sous forme de bibliothèque
add_library(uwb src/crc16.c src/frame.c)
target_include_directories(uwb PUBLIC include)

# Le test, lié à la bibliothèque
enable_testing()
add_executable(test_crc16 tests/unit/test_crc16.c)
target_link_libraries(test_crc16 PRIVATE uwb)
add_test(NAME crc16 COMMAND test_crc16)
add_executable(test_frame tests/unit/test_frame.c)
target_link_libraries(test_frame PRIVATE uwb)
add_test(NAME frame COMMAND test_frame)
