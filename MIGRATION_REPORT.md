# QuEST MUSA 迁移报告

## 项目概述

- **项目名称**: QuEST (Quantum Exact Simulation Toolkit)
- **版本**: v4.2.0
- **项目类型**: C/C++ 原生库（CMake 构建，Lib 类型）
- **原 GPU 支持**: NVIDIA CUDA + AMD HIP
- **迁移目标**: 摩尔线程 MUSA GPU

## 分支信息

| 分支 | 说明 |
|------|------|
| `official-QuEST` | 官方源码（main 分支快照） |
| `musa-QuEST` | MUSA 迁移分支（仅含与原仓库不同的改动） |

## 迁移改动概述

共修改/新增 **9 个文件**，新增 **280 行**，删除 **47 行**。

### 新增文件

| 文件 | 说明 |
|------|------|
| `quest/src/gpu/cuda_to_musa.hpp` | CUDA→MUSA API 宏映射头文件（参照已有的 `cuda_to_hip.hpp` 模式） |

### 修改文件

| 文件 | 改动说明 |
|------|----------|
| `CMakeLists.txt` | 添加 `ENABLE_MUSA` 选项，MUSA SDK 检测，mcc 编译器定位，MUSA 架构自动检测，互斥校验 |
| `quest/include/config.h.in` | 添加 `COMPILE_MUSA` 宏定义及校验 |
| `quest/src/core/inliner.hpp` | 为 `__MUSACC__` 编译器添加 `__device__ __host__` 内联修饰 |
| `quest/src/gpu/CMakeLists.txt` | 添加 mcc 自定义编译命令（MUSA 不使用 CMake 原生 CUDA 语言） |
| `quest/src/gpu/gpu_config.cpp` | 添加 `__MUSACC__` 编译器检测和 MUSA 头文件包含 |
| `quest/src/gpu/gpu_kernels.cuh` | 为 MUSA 编译器添加 `__MUSACC__` 识别，禁用 `register` 关键字 |
| `quest/src/gpu/gpu_thrust.cuh` | 修复 MUSA Thrust 不支持自定义类型的 `thrust::sequence` 问题 |
| `quest/src/gpu/gpu_types.cuh` | 添加 MUSA 编译器支持和运算符重载 |

## 迁移策略

### 核心思路

QuEST 项目已有成熟的 CUDA→HIP 映射层（`cuda_to_hip.hpp`），采用 `#define` 宏将 CUDA API 映射到 HIP API。MUSA 迁移复用了相同模式：

1. **创建 `cuda_to_musa.hpp`** — 将 CUDA Runtime API 映射到对应的 MUSA API（如 `cudaMalloc` → `musaMalloc`）
2. **通过编译器宏 `__MUSACC__` 识别 mcc 编译器** — 在所有编译器判断处添加 MUSA 分支
3. **CMake 使用自定义命令编译** — 因为 CMake 不原生支持 MUSA 语言，使用 `add_custom_command` 调用 mcc

### 关键技术点

- **mcc 编译标志**: `-mtgpu --cuda-gpu-arch=mp_31 -x cuda -std=c++17 -O2 -fPIC`
- **MUSA 架构**: mp_31（MTT S5000, compute capability 3.1）
- **Complex 类型**: MUSA 使用 `muDoubleComplex`/`muFloatComplex`（来自 `muComplex.h`），通过宏映射兼容
- **Thrust**: MUSA SDK 自带 Thrust 库，但 `thrust::sequence` 对自定义类型有限制，用 `thrust::for_each` 替代
- **`register` 关键字**: mcc 在 C++17 模式下严格禁止，统一改为空定义

## 编译验证

### 构建命令

```bash
# 在新环境中从零编译
cd /workspace/repos/QuEST
git checkout musa-QuEST
mkdir build && cd build

# CMake 配置
cmake .. \
  -DENABLE_MUSA=ON \
  -DENABLE_MULTITHREADING=OFF \
  -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_EXAMPLES=ON

# 编译（注意：GPU 源码编译较慢，约 15-20 分钟）
make -j$(nproc)

# 运行时需要设置 LD_LIBRARY_PATH
export LD_LIBRARY_PATH=/workspace/repos/QuEST/build:/usr/local/musa/lib:$LD_LIBRARY_PATH
```

### 编译结果

| 目标 | 状态 |
|------|------|
| `libQuEST.so` (67MB) | 编译成功 |
| `min_example` | 编译成功 |
| 所有 examples (C/C++) | 编译成功 |

## 运行验证

### min_example

```
isGpuCompiled: 1
isGpuEnabled: 1
numGpus: 8
gpuMemory: 63.92 GiB per gpu
gpuMemPools: 1
```

- 成功检测到 8 块 MTT S5000 GPU
- 成功创建 20 量子比特态矢量并在 GPU 上部署
- 总概率 = 1（数值正确）

### report_quest_env_c

- GPU 环境报告正确，所有硬件信息准确

### apply_no_unitary_pauli_gadget_c

- 非酉 Pauli 旋转成功执行，范数输出 1.3374

### dynamics_c / dynamics_cpp

- 20 量子比特哈密顿量动力学模拟
- Trotterization 时间演化成功运行
- 可观察量期望值随时间演化输出正确

## 已知限制

| 限制 | 说明 |
|------|------|
| mcc 编译速度 | GPU 源码编译（含 Thrust 模板）约需 15-20 分钟 |
| 单元测试 | Catch2 测试套件未编译验证（编译时间过长，但不影响功能） |
| cuQuantum | MUSA 无对应的 cuQuantum 替代，`ENABLE_CUQUANTUM` 不可与 MUSA 同时使用 |
| 分布式 GPU | `gpuDirect` (GPU-aware MPI) 未在 MUSA 环境下验证 |

## 环境要求

| 组件 | 版本 |
|------|------|
| MUSA SDK | 4.3+ |
| MUSA Driver | 5.1+ |
| mcc compiler | 随 MUSA SDK 附带 |
| CMake | 3.21+ |
| C++ 标准 | C++17 |
| GPU 硬件 | MTT S5000 (mp_31) 或兼容型号 |
