cmake_minimum_required(VERSION 3.15)
project(KMeansBench CXX)

if(NOT CMAKE_BUILD_TYPE) # чтобы сохранялась отладочная инфа
    set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -g -march=native -Wall -Wextra")



add_executable(kmeans_bench src/main.cpp src/kmeansScalar.cpp src/matrix.cpp src/kmeansOmp.cpp)

if(CMAKE_CXX_COMPILER_ID MATCHES "IntelLLVM")
    target_link_options(kmeans_bench PRIVATE "-Wl,-rpath,/home/maksim/intel/oneapi/compiler/latest/lib")
endif()
find_package(OpenMP REQUIRED)
target_link_libraries(kmeans_bench PRIVATE OpenMP::OpenMP_CXX)
target_include_directories(kmeans_bench PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)