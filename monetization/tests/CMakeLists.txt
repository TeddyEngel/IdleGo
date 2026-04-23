cmake_minimum_required(VERSION 3.20)

add_executable(engine_monetization_tests
  HardCurrencyManagerTests.cpp
)

target_link_libraries(engine_monetization_tests PRIVATE
  engine_monetization
  GTest::gtest_main
)

target_include_directories(engine_monetization_tests PRIVATE 
  ${CMAKE_SOURCE_DIR}/engine/monetization/include
  ${CMAKE_SOURCE_DIR}/engine/core/include
)

add_test(NAME engine_monetization_tests COMMAND engine_monetization_tests)
