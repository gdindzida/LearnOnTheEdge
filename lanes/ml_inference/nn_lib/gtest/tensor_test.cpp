#include "tensor.h"

#include <gtest/gtest.h>

namespace {
constexpr std::size_t gc_rows = 2;
constexpr std::size_t gc_columns = 3;
constexpr std::size_t gc_elementCount = gc_rows * gc_columns;

using test_tensor_t = nn_lib::tensor_view_t<int, 2>;

TEST(TensorView, ExposesDataAndShape) {
  std::array<int, gc_elementCount> storage{};
  test_tensor_t tensor(storage.data(), {gc_rows, gc_columns});

  EXPECT_EQ(tensor.data(), storage.data());
  EXPECT_EQ(tensor.shape(),
            (nn_lib::tensor_shape_t<2>{gc_rows, gc_columns}));
  EXPECT_EQ(tensor.size(), gc_elementCount);
}

TEST(TensorView, ProvidesMutableContiguousStorage) {
  std::array<int, gc_elementCount> storage{};
  test_tensor_t tensor(storage.data(), {gc_rows, gc_columns});

  tensor.data()[4] = 42;

  EXPECT_EQ(storage[4], 42);
}

TEST(TensorView, ComputesRankZeroSizeAsOne) {
  int value = 0;
  nn_lib::tensor_view_t<int, 0> tensor(&value, {});

  EXPECT_EQ(tensor.size(), 1U);
}
} // namespace
