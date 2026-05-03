cmake_minimum_required(VERSION 3.28)
project(qsim LANGUAGES CXX)

if(MSVC)
    add_compile_options(/openmp)
else()
    add_compile_options(-fno-lto)
endif()

include(../GetPybind11.cmake)

find_package(Python 3.10 REQUIRED)

include_directories(${PYTHON_INCLUDE_DIRS})
if(pybind11_FOUND)
    include_directories(${pybind11_INCLUDE_DIRS})
else()
    include_directories(${pybind11_SOURCE_DIR}/include)
endif()

set(MUSA_PATH "/usr/local/musa" CACHE PATH "MUSA SDK root")
find_program(MCC_EXECUTABLE mcc PATHS "${MUSA_PATH}/bin" NO_DEFAULT_PATH)
if(NOT MCC_EXECUTABLE)
    find_program(MCC_EXECUTABLE mcc)
endif()

if(NOT MCC_EXECUTABLE)
    message(FATAL_ERROR "mcc compiler not found. Set MUSA_PATH.")
endif()

message(STATUS "qsim MUSA: using mcc at ${MCC_EXECUTABLE}")

if(NOT MUSA_ARCH)
    execute_process(
        COMMAND python3 -c "from torch_musa.testing import get_musa_arch; print(get_musa_arch())"
        OUTPUT_VARIABLE MUSA_ARCH OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(NOT MUSA_ARCH)
        set(MUSA_ARCH "31" CACHE STRING "MUSA arch (default mp_31 for S5000)")
    endif()
endif()

message(STATUS "qsim MUSA: target arch mp_${MUSA_ARCH}")

set(MUSA_INCLUDE "${MUSA_PATH}/include")
set(MUSA_LIB_DIR "${MUSA_PATH}/lib")

set(MU_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/pybind_main_musa.cpp")
set(MU_OBJ "${CMAKE_CURRENT_BINARY_DIR}/pybind_main_musa.o")

add_custom_command(
    OUTPUT ${MU_OBJ}
    COMMAND ${MCC_EXECUTABLE}
        --cuda-gpu-arch=mp_${MUSA_ARCH}
        -O3 -std=c++17 -fPIC
        -I${MUSA_INCLUDE}
        -I${CMAKE_CURRENT_SOURCE_DIR}/../../lib
        -I${CMAKE_CURRENT_SOURCE_DIR}/..
        -I${PYTHON_INCLUDE_DIRS}
        $<IF:$<BOOL:${pybind11_FOUND}>,${pybind11_INCLUDE_DIRS},${pybind11_SOURCE_DIR}/include>
        -c ${MU_SOURCE} -o ${MU_OBJ}
    DEPENDS ${MU_SOURCE}
    COMMENT "Compiling MUSA pybind module"
)

add_library(qsim_musa MODULE ${MU_OBJ})
set_target_properties(qsim_musa PROPERTIES
    LINKER_LANGUAGE CXX
    PREFIX "${PYTHON_MODULE_PREFIX}"
    SUFFIX "${PYTHON_MODULE_EXTENSION}"
)
target_link_directories(qsim_musa PRIVATE ${MUSA_LIB_DIR})
target_link_libraries(qsim_musa PRIVATE musart musa qsim_openmp_config)
