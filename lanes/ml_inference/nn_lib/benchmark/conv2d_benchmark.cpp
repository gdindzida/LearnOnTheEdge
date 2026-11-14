#include "layer.h"

#include <benchmark/benchmark.h>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

struct conv2d_case_t {
  std::size_t inputChannels;
  std::size_t outputChannels;
  std::size_t spatialSize;
};

void benchmark_conv2d(benchmark::State &state) {
  const conv2d_case_t benchmarkCase{
      static_cast<std::size_t>(state.range(0)),
      static_cast<std::size_t>(state.range(1)),
      static_cast<std::size_t>(state.range(2)),
  };
  constexpr std::size_t kernelSize = 3;
  constexpr std::size_t stride = 1;
  constexpr std::size_t padding = 1;

  const std::size_t inputElementCount =
      benchmarkCase.inputChannels * benchmarkCase.spatialSize *
      benchmarkCase.spatialSize;
  const std::size_t kernelElementCount =
      benchmarkCase.outputChannels * benchmarkCase.inputChannels *
      kernelSize * kernelSize;
  const std::size_t outputElementCount =
      benchmarkCase.outputChannels * benchmarkCase.spatialSize *
      benchmarkCase.spatialSize;

  std::vector<float> inputStorage(inputElementCount, 0.25F);
  std::vector<float> kernelStorage(kernelElementCount, 0.125F);
  std::vector<float> biasStorage(benchmarkCase.outputChannels, 0.5F);
  std::vector<float> outputStorage(outputElementCount);

  nn_lib::tensor_3d_f32_t input(
      inputStorage.data(),
      {benchmarkCase.inputChannels, benchmarkCase.spatialSize,
       benchmarkCase.spatialSize});
  nn_lib::tensor_4d_f32_t kernel(
      kernelStorage.data(),
      {benchmarkCase.outputChannels, benchmarkCase.inputChannels,
       kernelSize, kernelSize});
  nn_lib::tensor_1d_f32_t bias(biasStorage.data(),
                               {benchmarkCase.outputChannels});
  nn_lib::tensor_3d_f32_t output(
      outputStorage.data(),
      {benchmarkCase.outputChannels, benchmarkCase.spatialSize,
       benchmarkCase.spatialSize});

  for (auto _ : state) {
    benchmark::DoNotOptimize(inputStorage.data());
    benchmark::DoNotOptimize(kernelStorage.data());
    nn_lib::conv2d(input, kernel, bias, output, stride, padding);
    benchmark::DoNotOptimize(outputStorage.data());
    benchmark::ClobberMemory();
  }

  const std::size_t macsPerIteration =
      outputElementCount * benchmarkCase.inputChannels * kernelSize * kernelSize;
  state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) *
                          static_cast<int64_t>(macsPerIteration));
}

BENCHMARK(benchmark_conv2d)
    ->Args({16, 32, 28})
    ->Args({32, 64, 56})
    ->Args({64, 64, 112})
    ->Unit(benchmark::kMillisecond);

} // namespace
