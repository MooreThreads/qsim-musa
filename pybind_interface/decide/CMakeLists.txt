# Copyright 2019 Google LLC. All Rights Reserved.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

cmake_minimum_required(VERSION 3.28)
project(qsim LANGUAGES CXX)

include(CheckLanguage)
check_language(CUDA)

if(MSVC)
    add_compile_options(/openmp)
else()
    add_compile_options(-fno-lto)
endif()

if(APPLE)
    include_directories(
      "/usr/local/include"
      "/usr/local/opt/llvm/include"
      "/opt/homebrew/include"
      "/opt/homebrew/opt/llvm@19/include"
    )
    link_directories(
      "/usr/local/lib"
      "/usr/local/opt/llvm/lib"
      "/opt/homebrew/lib"
      "/opt/homebrew/opt/llvm@19/lib"
    )
endif()

include(../GetPybind11.cmake)

# Configure based on the detected platform
if(CMAKE_CUDA_COMPILER)
    include(../GetCUDAARCHS.cmake)
    add_library(qsim_decide MODULE decide.cpp)
    if(DEFINED ENV{CUQUANTUM_ROOT})
        target_compile_options(qsim_decide PRIVATE
            $<$<COMPILE_LANGUAGE:CUDA>:-D__CUSTATEVEC__>
        )
	target_compile_options(qsim_decide PRIVATE
            $<$<COMPILE_LANGUAGE:CUDA>:-D__CUSTATEVECEX__>
        )
    endif()
    find_package(Python3 3.10 REQUIRED COMPONENTS Interpreter Development)
    include_directories(${PYTHON_INCLUDE_DIRS} ${pybind11_SOURCE_DIR}/include)
    set_target_properties(qsim_decide PROPERTIES
        CUDA_ARCHITECTURES "${CMAKE_CUDA_ARCHITECTURES}"
        PREFIX "${PYTHON_MODULE_PREFIX}"
        SUFFIX "${PYTHON_MODULE_EXTENSION}"
    )
    set_source_files_properties(decide.cpp PROPERTIES LANGUAGE CUDA)

elseif(has_mcc)
    set(MUSA_PATH "/usr/local/musa" CACHE PATH "MUSA SDK root")
    find_program(MCC_EXECUTABLE mcc PATHS "${MUSA_PATH}/bin" NO_DEFAULT_PATH)
    if(NOT MCC_EXECUTABLE)
        find_program(MCC_EXECUTABLE mcc)
    endif()
    if(NOT MUSA_ARCH)
        execute_process(
            COMMAND python3 -c "from torch_musa.testing import get_musa_arch; print(get_musa_arch())"
            OUTPUT_VARIABLE MUSA_ARCH OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
        if(NOT MUSA_ARCH)
            set(MUSA_ARCH "31" CACHE STRING "MUSA arch")
        endif()
    endif()
    find_package(Python3 3.10 REQUIRED COMPONENTS Interpreter Development)
    set(DECIDE_OBJ "${CMAKE_CURRENT_BINARY_DIR}/decide.o")
    add_custom_command(
        OUTPUT ${DECIDE_OBJ}
        COMMAND ${MCC_EXECUTABLE}
            --cuda-gpu-arch=mp_${MUSA_ARCH}
            -O3 -std=c++17 -fPIC
            -I${MUSA_PATH}/include
            -I${Python3_INCLUDE_DIRS}
            $<IF:$<BOOL:${pybind11_FOUND}>,${pybind11_INCLUDE_DIRS},${pybind11_SOURCE_DIR}/include>
            -c ${CMAKE_CURRENT_SOURCE_DIR}/decide.cpp -o ${DECIDE_OBJ}
        DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/decide.cpp
        COMMENT "Compiling decide.cpp with mcc"
    )
    add_library(qsim_decide MODULE ${DECIDE_OBJ})
    set_target_properties(qsim_decide PROPERTIES
        LINKER_LANGUAGE CXX
        PREFIX "${PYTHON_MODULE_PREFIX}"
        SUFFIX "${PYTHON_MODULE_EXTENSION}"
    )
    target_link_directories(qsim_decide PRIVATE "${MUSA_PATH}/lib")
    target_link_libraries(qsim_decide PRIVATE musart musa)

elseif(has_hipcc)
    list(APPEND CMAKE_MODULE_PATH "/opt/rocm/lib/cmake/hip")
    find_package(HIP REQUIRED)
    hip_add_library(qsim_decide MODULE decide.cpp)
    set_source_files_properties(decide.cpp PROPERTIES LANGUAGE HIP)
    find_package(Python3 3.10 REQUIRED COMPONENTS Interpreter Development)
    include_directories(${PYTHON_INCLUDE_DIRS} ${pybind11_SOURCE_DIR}/include)
    set_target_properties(qsim_decide PROPERTIES
        PREFIX "${PYTHON_MODULE_PREFIX}"
        SUFFIX "${PYTHON_MODULE_EXTENSION}"
    )

else()
    pybind11_add_module(qsim_decide decide.cpp)
endif()

target_link_libraries(qsim_decide PRIVATE qsim_openmp_config)
