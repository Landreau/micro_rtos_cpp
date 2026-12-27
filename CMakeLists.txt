cmake_minimum_required(VERSION 3.10)
project(micro_rtos CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

set(KERNEL_SOURCES
    kernel/task.cpp
    kernel/scheduler.cpp
    kernel/rtos.cpp
)

find_package(Threads REQUIRED)

add_executable(micro_rtos main.cpp ${KERNEL_SOURCES})
target_link_libraries(micro_rtos Threads::Threads)

if(MSVC)
    target_compile_options(micro_rtos PRIVATE /W4)
else()
    target_compile_options(micro_rtos PRIVATE -Wall -Wextra -Wpedantic)
endif()

# --- IA : mlpack ---
set(MLPACK_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../mlpack/src"
    CACHE PATH "Dossier src de mlpack")
find_package(Armadillo REQUIRED)
find_package(OpenMP REQUIRED)

add_executable(sensor_demo main_sensor_demo.cpp ${KERNEL_SOURCES})
add_executable(entrainer tools/entrainer.cpp)
add_executable(generer tools/generer.cpp)

foreach(cible sensor_demo entrainer)
    target_include_directories(${cible} PRIVATE ${MLPACK_INCLUDE_DIR} ${ARMADILLO_INCLUDE_DIRS})
    target_link_libraries(${cible} ${ARMADILLO_LIBRARIES} OpenMP::OpenMP_CXX)
endforeach()

target_link_libraries(sensor_demo Threads::Threads)

if(MSVC)
    target_compile_options(sensor_demo PRIVATE /W4)
else()
    target_compile_options(sensor_demo PRIVATE -Wall -Wextra -Wpedantic)
endif()
