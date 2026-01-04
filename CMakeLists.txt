cmake_minimum_required(VERSION 3.15)
project(EmbeddedSystemSimulator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Library source files
set(LIB_SOURCES
    src/SimulationCore.cpp
    src/Component.cpp
    src/Sensor.cpp
    src/Actuator.cpp
    src/EventQueue.cpp
    src/Logger.cpp
    src/PIDController.cpp
    src/TaskScheduler.cpp
    src/DataLogger.cpp
    src/Statistics.cpp
    src/ConfigManager.cpp
    src/KalmanFilter.cpp
    src/StateMachine.cpp
)

# Create static library
add_library(embedded_sim_lib STATIC ${LIB_SOURCES})

# Main executable
add_executable(embedded_sim src/main.cpp)
target_link_libraries(embedded_sim embedded_sim_lib)

# Examples
add_executable(example_temperature examples/temperature_control.cpp)
target_link_libraries(example_temperature embedded_sim_lib)

add_executable(example_led examples/led_blink.cpp)
target_link_libraries(example_led embedded_sim_lib)

add_executable(example_motor_pid examples/motor_pid_control.cpp)
target_link_libraries(example_motor_pid embedded_sim_lib)

add_executable(example_rtos examples/rtos_multitask.cpp)
target_link_libraries(example_rtos embedded_sim_lib)

add_executable(example_autonomous examples/autonomous_vehicle.cpp)
target_link_libraries(example_autonomous embedded_sim_lib)

add_executable(example_kalman examples/kalman_filter_demo.cpp)
target_link_libraries(example_kalman embedded_sim_lib)

add_executable(example_drone examples/drone_state_machine.cpp)
target_link_libraries(example_drone embedded_sim_lib)

# Enable warnings
if(MSVC)
    target_compile_options(embedded_sim_lib PRIVATE /W4)
else()
    target_compile_options(embedded_sim_lib PRIVATE -Wall -Wextra -pedantic)
endif()
