add_executable(tensor_tests tensor_test.cpp)
target_link_libraries(tensor_tests PRIVATE nn_lib GTest::gtest_main)

add_executable(nn_lib_tests layer_test.cpp)
target_link_libraries(nn_lib_tests PRIVATE nn_lib GTest::gtest_main)
