#pragma once

#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <ostream>

namespace nn_lib {

template <size_t RANK>
using tensor_shape_t = std::array<size_t, RANK>;
template <size_t RANK>
using tensor_index_t = std::array<size_t, RANK>;

template <typename T, size_t RANK> class tensor_view_t {
public:
  constexpr tensor_view_t(T *data,
                          tensor_shape_t<RANK> shape) noexcept
      : m_data(data), m_shape(shape) {}

  T &operator[](const tensor_index_t<RANK> &index) {
    size_t linearIndex = 0;

    for (std::size_t dimension = 0; dimension < RANK;
         ++dimension) {
      // std::cout << "dim " << dimension << " = "
      //           << index[dimension] << " / "
      //           << m_shape[dimension] << std::endl;
      linearIndex =
          linearIndex * m_shape[dimension] + index[dimension];
    }

    // std::cout << "Accessing " << linearIndex << std::endl;
    return m_data[linearIndex];
  }

  constexpr T *data() const noexcept { return m_data; }

  constexpr const auto &shape() const noexcept {
    return m_shape;
  }

  [[nodiscard]] constexpr size_t size() const noexcept {
    size_t elementCount = 1;
    for (const size_t c_dimension : m_shape) {
      elementCount *= c_dimension;
    }
    return elementCount;
  }

private:
  T *m_data;
  tensor_shape_t<RANK> m_shape;
};

} // namespace nn_lib
