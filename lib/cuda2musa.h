// Copyright 2025 MooreThreads.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef SIMULATOR_CUDA2MUSA_H_
#define SIMULATOR_CUDA2MUSA_H_

#define cudaDeviceSynchronize    musaDeviceSynchronize
#define cudaError_t              musaError_t
#define cudaFree                 musaFree
#define cudaGetErrorString       musaGetErrorString
#define cudaMalloc               musaMalloc
#define cudaMemcpyAsync          musaMemcpyAsync
#define cudaMemcpyDeviceToDevice musaMemcpyDeviceToDevice
#define cudaMemcpyDeviceToHost   musaMemcpyDeviceToHost
#define cudaMemcpy               musaMemcpy
#define cudaMemcpyHostToDevice   musaMemcpyHostToDevice
#define cudaMemset               musaMemset
#define cudaPeekAtLastError      musaPeekAtLastError
#define cudaSuccess              musaSuccess

#define CUDA_R_32F               MUSA_R_32F
#define CUDA_R_64F               MUSA_R_64F
#define CUDA_C_32F               MUSA_C_32F
#define CUDA_C_64F               MUSA_C_64F

#endif  // SIMULATOR_CUDA2MUSA_H_
