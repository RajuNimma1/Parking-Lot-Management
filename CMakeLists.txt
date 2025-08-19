cmake_minimum_required(VERSION 3.16)
project(ParkingLotSystem LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Main application
add_executable(parking_app src/main.cpp src/ParkingLot.cpp src/Utils.cpp)

# Test executables
add_executable(test_parkinglot tests/test_parkinglot.cpp src/ParkingLot.cpp src/Utils.cpp)
add_executable(test_password tests/test_password.cpp src/ParkingLot.cpp src/Utils.cpp)
add_executable(test_parking_full tests/test_parking_full.cpp src/ParkingLot.cpp src/Utils.cpp)
add_executable(test_time tests/test_time.cpp src/Utils.cpp)
add_executable(test_utils tests/test_utils.cpp src/Utils.cpp)
add_executable(test_negative_values tests/test_negative_values.cpp src/ParkingLot.cpp src/Utils.cpp)

# Enable testing
enable_testing()

# Add tests
add_test(NAME parkinglot_tests COMMAND test_parkinglot)
add_test(NAME password_tests COMMAND test_password)
add_test(NAME parking_full_tests COMMAND test_parking_full)
add_test(NAME time_tests COMMAND test_time)
add_test(NAME utils_tests COMMAND test_utils)
add_test(NAME negative_values_tests COMMAND test_negative_values)
