cmake_minimum_required(VERSION 3.12)
project(matrix_lib LANGUAGES CXX)

set(OSBitness 32)
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(OSBitness 64)
endif()

add_executable(matrix_lib main.cpp)

find_package(OpenMP REQUIRED)
target_link_libraries(matrix_lib PRIVATE OpenMP::OpenMP_CXX)

if(MSVC)
    target_compile_options(matrix_lib PRIVATE 
        /O2 
        /fp:precise 
        /arch:AVX2 
    )
else()
    target_compile_options(matrix_lib PRIVATE 
        -O3 
        -march=native 
        -fno-fast-math
    )
endif()



target_include_directories(matrix_lib PRIVATE
    interface_based/matrix_math
    interface_based/statistics
    src/matrix_io
    src/optimized_math
    src/base_member_f
    src/matrix_core
    src/core_helper_f
    src/subtypes
    src
    test_functions
    )
