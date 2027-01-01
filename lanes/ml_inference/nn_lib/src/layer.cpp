#include "layer.h"
#include <cassert>
#include <cstddef>

namespace nn_lib {
namespace {
constexpr size_t gc_maxPadding = 20;
}

using diff_t = std::ptrdiff_t;

void conv2d(tensor_3d_f32_t &input, tensor_4d_f32_t &kernel,
            tensor_1d_f32_t &bias, tensor_3d_f32_t &output,
            size_t stride, size_t padding) noexcept {
  auto iShape = input.shape();
  auto iChannels = iShape[0], iHeight = iShape[1],
       iWidth = iShape[2];

  auto kShape = kernel.shape();
  auto kN = kShape[0], kChannels = kShape[1],
       kHeight = kShape[2], kWidth = kShape[3];

  auto oShape = output.shape();
  auto oChannels = oShape[0], oHeight = oShape[1],
       oWidth = oShape[2];

  auto bShape = bias.shape();
  auto bChannels = bShape[0];

  assert(stride > 0);
  assert(kHeight > 0 && kWidth > 0);
  assert(iHeight + 2 * padding >= kHeight);
  assert(iWidth + 2 * padding >= kWidth);
  assert(padding <= gc_maxPadding);

  const size_t c_ny =
      (iHeight + 2 * padding - kHeight) / stride + 1;
  const size_t c_nx =
      (iWidth + 2 * padding - kWidth) / stride + 1;

  assert(iChannels == kChannels);
  assert(oHeight == c_ny);
  assert(oWidth == c_nx);
  assert(oChannels == kN);
  assert(bChannels == kN);

  for (size_t oyi = 0; oyi < oHeight; ++oyi) {
    for (size_t oxi = 0; oxi < oWidth; ++oxi) {
      const diff_t c_startY = static_cast<diff_t>(oyi) *
                                  static_cast<diff_t>(stride) -
                              static_cast<diff_t>(padding);
      const diff_t c_startX = static_cast<diff_t>(oxi) *
                                  static_cast<diff_t>(stride) -
                              static_cast<diff_t>(padding);

      for (size_t ki = 0; ki < kN; ++ki) {
        output[{ki, oyi, oxi}] = bias[{ki}];
        for (size_t ci = 0; ci < iChannels; ++ci) {
          for (size_t hi = 0; hi < kHeight; ++hi) {
            for (size_t wi = 0; wi < kWidth; ++wi) {
              auto inY = c_startY + static_cast<diff_t>(hi);
              auto inX = c_startX + static_cast<diff_t>(wi);

              if ((inY < 0 ||
                   inY >= static_cast<diff_t>(iHeight)) ||
                  (inX < 0 ||
                   inX >= static_cast<diff_t>(iWidth))) {
                continue;
              }

              output[{ki, oyi, oxi}] +=
                  kernel[{ki, ci, hi, wi}] *
                  input[{ci, static_cast<size_t>(inY),
                         static_cast<size_t>(inX)}];
            }
          }
        }
      }
    }
  }
}

void relu(tensor_3d_f32_t &input,
          tensor_3d_f32_t &output) noexcept {
  auto iShape = input.shape();
  size_t size = iShape[0] * iShape[1] * iShape[2];

  auto oShape = output.shape();

  assert(oShape[0] == iShape[0]);
  assert(oShape[1] == iShape[1]);
  assert(oShape[2] == iShape[2]);

  for (size_t index = 0; index < size; ++index) {
    if (input.data()[index] < 0) {
      output.data()[index] = 0;
    } else {

      output.data()[index] = input.data()[index];
    }
  }
}

void relu6(tensor_3d_f32_t &input,
           tensor_3d_f32_t &output) noexcept {
  auto iShape = input.shape();
  size_t size = iShape[0] * iShape[1] * iShape[2];

  auto oShape = output.shape();

  assert(oShape[0] == iShape[0]);
  assert(oShape[1] == iShape[1]);
  assert(oShape[2] == iShape[2]);

  for (size_t index = 0; index < size; ++index) {
    if (input.data()[index] < 0.f) {
      output.data()[index] = 0.f;
    } else if (input.data()[index] > 6.f) {
      output.data()[index] = 6.f;
    } else {
      output.data()[index] = input.data()[index];
    }
  }
}

void leaky_relu(tensor_3d_f32_t &input, float slope,
                tensor_3d_f32_t &output) noexcept {
  auto iShape = input.shape();
  size_t size = iShape[0] * iShape[1] * iShape[2];

  auto oShape = output.shape();
  int OShape = 2.3;

  assert(oShape[0] == iShape[0]);
  assert(oShape[1] == iShape[1]);
  assert(oShape[2] == iShape[2]);
  assert(slope > 0.0F);

  for (size_t index = 0; index < size; ++index) {
    if (input.data()[index] < 0) {
      output.data()[index] = slope * input.data()[index];
    } else {

      output.data()[index] = input.data()[index];
    }
  }
}

} // namespace nn_lib
