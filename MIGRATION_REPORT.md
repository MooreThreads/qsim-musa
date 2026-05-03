# qsim CUDA-to-MUSA 迁移报告

## 项目概述

- **项目名称**: qsim (Google Quantum AI 量子电路模拟器)
- **原始版本**: main 分支 (commit 376938d)
- **构建系统**: Makefile + CMake + setup.py (混合构建)
- **项目类型**: App (独立应用 + Python 扩展)
- **CUDA 依赖**: 原生 CUDA Runtime API (非 PyTorch), 无 cuBLAS/cuDNN 依赖

## 分支管理

| 分支 | 描述 |
|------|------|
| `official-qsim` | 官方仓库原始源码 |
| `musa-qsim` | MUSA 迁移分支 |

## 迁移策略

qsim 已有 AMD HIP 移植层 (`lib/cuda2hip.h`)，采用宏定义映射 CUDA API 到 HIP API。
MUSA 迁移采用相同模式：创建 `lib/cuda2musa.h` 映射头文件，并在所有 CUDA 相关头文件中
添加 `#elif defined(__MUSACC__)` 分支，include MUSA SDK 头文件和映射文件。

## 修改文件清单

### 新增文件

| 文件 | 说明 |
|------|------|
| `lib/cuda2musa.h` | CUDA-to-MUSA API 宏映射 (仿照 cuda2hip.h) |
| `pybind_interface/musa/pybind_main_musa.h` | MUSA pybind 模块头文件 |
| `pybind_interface/musa/pybind_main_musa.cpp` | MUSA pybind 模块实现 |
| `pybind_interface/musa/CMakeLists.txt` | MUSA pybind 模块 CMake 构建 |

### 修改文件

| 文件 | 修改内容 |
|------|----------|
| `lib/util_cuda.h` | 添加 `__MUSACC__` 分支，include musa.h/musa_runtime.h/cuda2musa.h |
| `lib/vectorspace_cuda.h` | 添加 `__MUSACC__` 分支 |
| `lib/statespace_cuda.h` | 添加 `__MUSACC__` 分支 |
| `lib/simulator_cuda_kernels.h` | 添加 `__MUSACC__` 分支 |
| `lib/statespace_cuda_kernels.h` | 添加 `__MUSACC__` 分支 |
| `pybind_interface/decide/decide.cpp` | 添加 MUSA GPU 检测 (enum MUSA=4) |
| `pybind_interface/decide/CMakeLists.txt` | 添加 mcc 编译路径 |
| `CMakeLists.txt` | 添加 mcc 检测和 pybind_interface/musa 子目录 |
| `setup.py` | 添加 mcc 检测和 qsim_musa 扩展模块 |
| `Makefile` | 添加 MUSA 编译器变量、构建目标、测试目标 |
| `apps/Makefile` | 添加 MUSA 构建规则 (%musa.x) |
| `tests/Makefile` | 添加 MUSA 测试构建规则 (%musa_test.x) |
| `qsimcirq/__init__.py` | 添加 MUSA 模块加载 (instr==4) |

## CUDA API 映射 (cuda2musa.h)

| CUDA API | MUSA API |
|----------|----------|
| `cudaDeviceSynchronize` | `musaDeviceSynchronize` |
| `cudaError_t` | `musaError_t` |
| `cudaFree` | `musaFree` |
| `cudaGetErrorString` | `musaGetErrorString` |
| `cudaMalloc` | `musaMalloc` |
| `cudaMemcpy` | `musaMemcpy` |
| `cudaMemcpyAsync` | `musaMemcpyAsync` |
| `cudaMemcpyDeviceToDevice` | `musaMemcpyDeviceToDevice` |
| `cudaMemcpyDeviceToHost` | `musaMemcpyDeviceToHost` |
| `cudaMemcpyHostToDevice` | `musaMemcpyHostToDevice` |
| `cudaMemset` | `musaMemset` |
| `cudaPeekAtLastError` | `musaPeekAtLastError` |
| `cudaSuccess` | `musaSuccess` |
| `CUDA_R_32F` | `MUSA_R_32F` |
| `CUDA_R_64F` | `MUSA_R_64F` |
| `CUDA_C_32F` | `MUSA_C_32F` |
| `CUDA_C_64F` | `MUSA_C_64F` |

## 编译验证

### 编译环境
- **mcc 版本**: 4.3.6
- **目标架构**: mp_31 (MTT S5000)
- **MUSA SDK**: /usr/local/musa

### 编译结果

| 目标 | 状态 | 说明 |
|------|------|------|
| `apps/qsim_base_musa.x` | 成功 | 基础量子模拟器 |
| `apps/qsim_qtrajectory_musa.x` | 失败 | mcc 后端 ISel 错误 (共享内存大模板) |
| `tests/simulator_musa_test.x` | 失败 | 同上 (ExpectationValueH_Kernel<4>) |
| `tests/statespace_musa_test.x` | 失败 | googletest 链接问题 |

### 已知问题

1. **mcc 后端 ISel 限制**: `ExpectationValueH_Kernel<4>` 模板实例化导致共享内存加载
   产生 `v32i32` 向量类型，触发 mcc 后端 "Cannot select" 错误。这是 mcc 编译器限制，
   非代码问题。建议：等待 mcc 版本更新，或降低模板参数 G 的最大值。

2. **cuStateVec 相关**: custatevec/custatevecex 模块未迁移（MUSA 无等价库）。

## 新环境编译运行命令

```bash
# 1. 确保 MUSA SDK 已安装 (/usr/local/musa)
# 2. 克隆仓库并切换到 musa 分支
git clone <repo_url> qsim
cd qsim
git checkout musa-qsim

# 3. 编译基础 MUSA app
export MUSA_HOME=/usr/local/musa
export MCC=/usr/local/musa/bin/mcc
make qsim-musa

# 4. 运行 (需要 MT GPU)
./apps/qsim_base_musa.x -c circuits/circuit_q24

# 5. 编译 Python 扩展 (pip install)
pip install -e . -v

# 6. 使用 Makefile 编译测试
make musa-tests
make run-musa-tests
```

## 迁移方法总结

本次迁移采用 **宏映射层** 方式（与项目已有的 HIP 移植层一致），最小化代码改动：
- 不修改任何原始 CUDA 源文件的逻辑
- 通过预处理器分支选择 MUSA 路径
- 构建系统通过检测 mcc 编译器自动启用 MUSA 构建
- Python 层通过 detect_gpu() 返回值自动加载 MUSA 模块
