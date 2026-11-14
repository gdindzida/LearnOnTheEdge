# Roadmap

## Navigation

- [Home](../../README.md)
- [Parent: Learning lanes](../README.md)
- **Children**
  - [Tensor library](nn_lib/tensor_lib/README.md) — tensor-view foundation for MLIN-0.

## MLIN-3: Decoder Operations
**Status:** Not Started  
**Hardware:** Linux PC

### Practical
- Implement `conv_transpose2d`.
- Implement `concat_channels`.
- Implement the required output activation (`relu` or `sigmoid`).
- Test 2×2 transposed convolution with stride 2.
- Test channel concatenation with different channel counts.
- Compare results against PyTorch.

### Theoretical
- Transposed convolution and spatial upsampling.
- Overlapping kernel contributions.
- Encoder–decoder architectures.
- Skip connections and feature concatenation.
- Disparity estimation and depth representation.

### Definition of Done
- All decoder operations pass numerical tests.
- Results match the reference implementation.

---

## MLIN-4: Complete μPyD-Net Inference
**Status:** Not Started  
**Hardware:** Linux PC

### Practical
- Select a pretrained μPyD-Net checkpoint.
- Inspect the network architecture and layer parameters.
- Export weights into a simple binary format.
- Implement complete layer-by-layer inference in C++.
- Use statically allocated activation buffers.
- Compare intermediate feature maps against PyTorch.
- Generate a depth/disparity map from a 48×48 RGB image.

### Theoretical
- Neural network computation graphs.
- Weight serialization and tensor layouts.
- Activation memory lifetime and buffer reuse.
- Static memory planning.
- Numerical error propagation.
- Relative disparity vs. absolute metric depth.

### Definition of Done
- Complete inference runs in C++ without dynamic allocation.
- Output matches the selected reference model within a defined tolerance.

---

## MLIN-5: MCU Deployment and Benchmarking
**Status:** Not Started  
**Hardware:** STM32 / ESP32

### Practical
- Port the C++ inference implementation to the MCU.
- Store model weights in flash memory.
- Allocate activation buffers statically.
- Run inference using a fixed test image.
- Compare MCU output against the Linux reference.
- Measure RAM usage, flash usage, and inference latency.
- Identify computational and memory bottlenecks.

### Theoretical
- MCU memory hierarchy.
- Stack, heap, and static allocation.
- Flash memory access and bandwidth.
- CPU cache and memory alignment.
- Floating-point performance on embedded processors.
- Introduction to int8 quantization.

### Definition of Done
- μPyD-Net successfully runs on an MCU.
- Output matches the Linux reference within a defined tolerance.
- RAM, flash, and inference latency are measured.

---

## Future Work

**Hardware:** STM32, ESP32, Radxa Dragon Q6A

- Implement int8 quantization.
- Optimize convolution kernels.
- Implement activation buffer reuse.
- Explore SIMD and hardware acceleration.
- Benchmark different embedded platforms.
- Integrate a camera for real-time depth estimation.