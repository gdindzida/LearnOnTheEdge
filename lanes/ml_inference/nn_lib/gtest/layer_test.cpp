#include "layer.h"

#include <array>

#include <gtest/gtest.h>

namespace {

TEST(Conv2d, AppliesKernelAndBiasToASingleChannelInput) {
  // Input and output use (channels, height, width); kernels use
  // (output_channels, input_channels, kernel_height, kernel_width).
  std::array<float, 9> inputStorage{
      1.0F, 2.0F, 3.0F,
      4.0F, 5.0F, 6.0F,
      7.0F, 8.0F, 9.0F,
  };
  std::array<float, 4> kernelStorage{
      1.0F, 0.0F,
      0.0F, -1.0F,
  };
  std::array<float, 1> biasStorage{0.5F};
  std::array<float, 4> outputStorage{};

  nn_lib::tensor_3d_f32_t input(inputStorage.data(), {1, 3, 3});
  nn_lib::tensor_4d_f32_t kernel(kernelStorage.data(), {1, 1, 2, 2});
  nn_lib::tensor_1d_f32_t bias(biasStorage.data(), {1});
  nn_lib::tensor_3d_f32_t output(outputStorage.data(), {1, 2, 2});

  nn_lib::conv2d(input, kernel, bias, output, 1, 0);

  EXPECT_FLOAT_EQ(outputStorage[0], -3.5F);
  EXPECT_FLOAT_EQ(outputStorage[1], -3.5F);
  EXPECT_FLOAT_EQ(outputStorage[2], -3.5F);
  EXPECT_FLOAT_EQ(outputStorage[3], -3.5F);
}

TEST(Conv2d, AccumulatesAcrossInputChannelsForEachOutputChannel) {
  std::array<float, 8> inputStorage{
      1.0F, 2.0F,
      3.0F, 4.0F,
      10.0F, 20.0F,
      30.0F, 40.0F,
  };
  std::array<float, 16> kernelStorage{
      // Output channel 0.
      1.0F, 1.0F, 1.0F, 1.0F,
      0.5F, 0.5F, 0.5F, 0.5F,
      // Output channel 1.
      1.0F, 0.0F, 0.0F, -1.0F,
      0.0F, 1.0F, -1.0F, 0.0F,
  };
  std::array<float, 2> biasStorage{1.0F, -2.0F};
  std::array<float, 2> outputStorage{};

  nn_lib::tensor_3d_f32_t input(inputStorage.data(), {2, 2, 2});
  nn_lib::tensor_4d_f32_t kernel(kernelStorage.data(), {2, 2, 2, 2});
  nn_lib::tensor_1d_f32_t bias(biasStorage.data(), {2});
  nn_lib::tensor_3d_f32_t output(outputStorage.data(), {2, 1, 1});

  nn_lib::conv2d(input, kernel, bias, output, 1, 0);

  EXPECT_FLOAT_EQ(outputStorage[0], 61.0F);
  EXPECT_FLOAT_EQ(outputStorage[1], -15.0F);
}

TEST(Conv2d, UsesStrideAndZeroPadding) {
  std::array<float, 9> inputStorage{
      1.0F, 2.0F, 3.0F,
      4.0F, 5.0F, 6.0F,
      7.0F, 8.0F, 9.0F,
  };
  std::array<float, 4> kernelStorage{
      1.0F, 2.0F,
      3.0F, 4.0F,
  };
  std::array<float, 1> biasStorage{0.0F};
  std::array<float, 4> outputStorage{};

  nn_lib::tensor_3d_f32_t input(inputStorage.data(), {1, 3, 3});
  nn_lib::tensor_4d_f32_t kernel(kernelStorage.data(), {1, 1, 2, 2});
  nn_lib::tensor_1d_f32_t bias(biasStorage.data(), {1});
  nn_lib::tensor_3d_f32_t output(outputStorage.data(), {1, 2, 2});

  nn_lib::conv2d(input, kernel, bias, output, 2, 1);

  EXPECT_FLOAT_EQ(outputStorage[0], 4.0F);
  EXPECT_FLOAT_EQ(outputStorage[1], 18.0F);
  EXPECT_FLOAT_EQ(outputStorage[2], 36.0F);
  EXPECT_FLOAT_EQ(outputStorage[3], 77.0F);
}


TEST(Conv2d, HandlesMultipleChannelsFiltersAndLargerSpatialDimensions) {
  // (input_channels, input_height, input_width) = (2, 4, 5)
  std::array<float, 40> inputStorage{
      1.0F, 2.0F, 3.0F, 4.0F, 5.0F,
      6.0F, 7.0F, 8.0F, 9.0F, 10.0F,
      11.0F, 12.0F, 13.0F, 14.0F, 15.0F,
      16.0F, 17.0F, 18.0F, 19.0F, 20.0F,
      21.0F, 22.0F, 23.0F, 24.0F, 25.0F,
      26.0F, 27.0F, 28.0F, 29.0F, 30.0F,
      31.0F, 32.0F, 33.0F, 34.0F, 35.0F,
      36.0F, 37.0F, 38.0F, 39.0F, 40.0F,
  };
  // (output_channels, input_channels, kernel_height, kernel_width)
  std::array<float, 36> kernelStorage{
      // Output channel 0.
      1.0F, 0.0F, -1.0F, 2.0F, 0.0F, 1.0F,
      0.0F, 1.0F, 1.0F, 0.0F, 2.0F, -1.0F,
      // Output channel 1.
      -1.0F, 2.0F, 0.0F, 1.0F, 1.0F, 0.0F,
      1.0F, 1.0F, -1.0F, 0.0F, 0.0F, 2.0F,
      // Output channel 2.
      2.0F, -1.0F, 1.0F, 0.0F, 0.0F, 1.0F,
      0.0F, 2.0F, 1.0F, -1.0F, -2.0F, 1.0F,
  };
  std::array<float, 3> biasStorage{0.5F, -1.0F, 2.0F};
  std::array<float, 18> outputStorage{};

  nn_lib::tensor_3d_f32_t input(inputStorage.data(), {2, 4, 5});
  nn_lib::tensor_4d_f32_t kernel(kernelStorage.data(), {3, 2, 3, 2});
  nn_lib::tensor_1d_f32_t bias(biasStorage.data(), {3});
  nn_lib::tensor_3d_f32_t output(outputStorage.data(), {3, 2, 3});

  nn_lib::conv2d(input, kernel, bias, output, 2, 1);

  const std::array<float, 18> expected{
      -17.5F, 60.5F, 68.5F,
      28.5F, 135.5F, 147.5F,
      52.0F, 43.0F, 49.0F,
      120.0F, 137.0F, 149.0F,
      13.0F, -15.0F, -13.0F,
      69.0F, 57.0F, 65.0F,
  };

  for (std::size_t index = 0; index < outputStorage.size(); ++index) {
    EXPECT_FLOAT_EQ(outputStorage[index], expected[index]) << "index " << index;
  }
}

TEST(Relu, ReplacesNegativeValuesAndPreservesNonNegativeValues) {
  std::array<float, 8> storage{
      -4.5F, -0.001F, 0.0F, 0.25F,
      3.0F, -8.0F, 6.5F, 1.0F,
  };
  std::array<float, 8> outputStorage{};
  nn_lib::tensor_3d_f32_t input(storage.data(), {2, 2, 2});
  nn_lib::tensor_3d_f32_t output(outputStorage.data(), {2, 2, 2});

  nn_lib::relu(input, output);

  const std::array<float, 8> expected{
      0.0F, 0.0F, 0.0F, 0.25F,
      3.0F, 0.0F, 6.5F, 1.0F,
  };
  EXPECT_EQ(outputStorage, expected);
}

TEST(Relu6, ClampsValuesToTheClosedZeroToSixRange) {
  std::array<float, 8> storage{
      -4.5F, -0.001F, 0.0F, 0.25F,
      3.0F, 6.0F, 6.001F, 12.0F,
  };
  std::array<float, 8> outputStorage{};
  nn_lib::tensor_3d_f32_t input(storage.data(), {2, 2, 2});
  nn_lib::tensor_3d_f32_t output(outputStorage.data(), {2, 2, 2});

  nn_lib::relu6(input, output);

  const std::array<float, 8> expected{
      0.0F, 0.0F, 0.0F, 0.25F,
      3.0F, 6.0F, 6.0F, 6.0F,
  };
  EXPECT_EQ(outputStorage, expected);
}

TEST(LeakyRelu, ScalesOnlyNegativeValues) {
  std::array<float, 8> storage{
      -4.0F, -0.5F, 0.0F, 0.25F,
      3.0F, -8.0F, 6.5F, 1.0F,
  };
  std::array<float, 8> outputStorage{};
  nn_lib::tensor_3d_f32_t input(storage.data(), {2, 2, 2});
  nn_lib::tensor_3d_f32_t output(outputStorage.data(), {2, 2, 2});

  nn_lib::leaky_relu(input, 0.1F, output);

  const std::array<float, 8> expected{
      -0.4F, -0.05F, 0.0F, 0.25F,
      3.0F, -0.8F, 6.5F, 1.0F,
  };
  for (std::size_t index = 0; index < outputStorage.size(); ++index) {
    EXPECT_FLOAT_EQ(outputStorage[index], expected[index]) << "index " << index;
  }
}

TEST(Conv2d, AppliesOneByOneKernelAtEveryInputPosition) {
  std::array<float, 6> inputStorage{
      1.0F, -2.0F, 3.0F,
      4.0F, 5.0F, -6.0F,
  };
  std::array<float, 1> kernelStorage{2.5F};
  std::array<float, 1> biasStorage{-0.5F};
  std::array<float, 6> outputStorage{};

  nn_lib::tensor_3d_f32_t input(inputStorage.data(), {1, 2, 3});
  nn_lib::tensor_4d_f32_t kernel(kernelStorage.data(), {1, 1, 1, 1});
  nn_lib::tensor_1d_f32_t bias(biasStorage.data(), {1});
  nn_lib::tensor_3d_f32_t output(outputStorage.data(), {1, 2, 3});

  nn_lib::conv2d(input, kernel, bias, output, 1, 0);

  const std::array<float, 6> expected{
      2.0F, -5.5F, 7.0F,
      9.5F, 12.0F, -15.5F,
  };
  for (std::size_t index = 0; index < outputStorage.size(); ++index) {
    EXPECT_FLOAT_EQ(outputStorage[index], expected[index]) << "index " << index;
  }
}

TEST(Conv2d, AppliesThreeByThreeKernel) {
  std::array<float, 16> inputStorage{
      1.0F, 2.0F, 3.0F, 4.0F,
      5.0F, 6.0F, 7.0F, 8.0F,
      9.0F, 10.0F, 11.0F, 12.0F,
      13.0F, 14.0F, 15.0F, 16.0F,
  };
  std::array<float, 9> kernelStorage{
      1.0F, 1.0F, 1.0F,
      1.0F, 1.0F, 1.0F,
      1.0F, 1.0F, 1.0F,
  };
  std::array<float, 1> biasStorage{0.5F};
  std::array<float, 4> outputStorage{};

  nn_lib::tensor_3d_f32_t input(inputStorage.data(), {1, 4, 4});
  nn_lib::tensor_4d_f32_t kernel(kernelStorage.data(), {1, 1, 3, 3});
  nn_lib::tensor_1d_f32_t bias(biasStorage.data(), {1});
  nn_lib::tensor_3d_f32_t output(outputStorage.data(), {1, 2, 2});

  nn_lib::conv2d(input, kernel, bias, output, 1, 0);

  const std::array<float, 4> expected{
      54.5F, 63.5F,
      90.5F, 99.5F,
  };
  for (std::size_t index = 0; index < outputStorage.size(); ++index) {
    EXPECT_FLOAT_EQ(outputStorage[index], expected[index]) << "index " << index;
  }
}

} // namespace
