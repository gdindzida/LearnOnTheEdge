# Neural-network library

This C++17 project contains the foundation for neural-network work: a
header-only tensor view and an in-progress layer library.

## Tensor views

`tensor_view_t<T, RANK>` is a lightweight non-owning view of contiguous tensor
data. It stores a pointer and runtime shape; it does not own, allocate,
initialize, index, or transform the underlying storage.

```cpp
#include <array>
#include "tensor.h"

std::array<float, 6> storage{};
nn_lib::tensor_view_t<float, 2> tensor(storage.data(), {2, 3});

tensor.data()[5] = 1.0F;
```

The caller owns the storage and is responsible for ensuring that it is large
enough for the shape and outlives the view. The view assumes contiguous,
row-major storage; transposes, slices, padded rows, arbitrary strides, and
bounds checking are out of scope.

`data()` exposes the stored pointer, `shape()` returns immutable metadata, and
`size()` returns the product of the dimensions (or one for a rank-zero view).

## Build and test

From this directory, configure and build the tests with Ninja:

```sh
cmake -S . -B build/linux-x64 -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/linux-x64 --target tensor_tests nn_lib_tests
ctest --test-dir build/linux-x64 --output-on-failure
```

CMake fetches GoogleTest and Google Benchmark during configuration.

## Benchmark

Build and run the Conv2D benchmark with:

```sh
cmake --build build/linux-x64 --target conv2d_benchmark
./build/linux-x64/conv2d_benchmark
```


With GCC or a Clang-compatible compiler, Release builds add `-O2` for C++
compilation after CMake's default Release flags. Other build types retain their
usual compiler options.

## AArch64

Follow the [local toolchain setup](../../../common/tools/aarch64/README.md) first. Set
`REPO_ROOT` to the absolute repository path, then configure and build:

```sh
export REPO_ROOT=/absolute/path/to/LearnOnTheEdge

cmake -S . -B build/linux-aarch64 -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE="$REPO_ROOT/common/tools/aarch64/toolchain.cmake"
cmake --build build/linux-aarch64 --target tensor_tests
```

Run the AArch64 tensor-view tests on the Q6A:

```sh
./build/linux-aarch64/gtest/tensor_tests
```
