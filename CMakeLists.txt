cmake_minimum_required(VERSION 3.20)
project(Task1_AccessControl)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(task1
        task1/main.cpp
        task1/src/access_system.cpp
        task1/src/turnstile.cpp
        task1/src/employee.cpp
)

target_include_directories(task1 PRIVATE task1/include)
target_link_libraries(task1 PRIVATE Threads::Threads)

cmake_minimum_required(VERSION 3.20)
project(Task2_ProductionLine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)


add_executable(task2
        task2/main.cpp
        task2/src/production_line.cpp
        task2/src/machine.cpp
        task2/src/order.cpp
)

target_include_directories(task2 PRIVATE task2/include)
target_link_libraries(task2 PRIVATE Threads::Threads)
