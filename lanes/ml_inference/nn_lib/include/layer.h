#pragma once

#include "tensor.h"
#include <cstddef>

namespace nn_lib {

using tensor_1d_f32_t = tensor_view_t<float, 1>;
using tensor_3d_f32_t = tensor_view_t<float, 3>;
using tensor_4d_f32_t = tensor_view_t<float, 4>;

void conv2d(tensor_3d_f32_t &input, tensor_4d_f32_t &krenel,
            tensor_1d_f32_t &bias, tensor_3d_f32_t &output,
            size_t stride, size_t padding) noexcept;

void relu(tensor_3d_f32_t &input,
          tensor_3d_f32_t &output) noexcept;

void relu6(tensor_3d_f32_t &input,
           tensor_3d_f32_t &output) noexcept;

void leaky_relu(tensor_3d_f32_t &input, float slope,
                tensor_3d_f32_t &output) noexcept;

} // namespace nn_lib
