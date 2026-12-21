cmake_minimum_required(VERSION 3.20)

add_executable(engine_monetization_tests
  HardCurrencyManagerTests.cpp
  PaymentManagerTests.cpp
  EntitlementModelTests.cpp
)

target_link_libraries(engine_monetization_tests PRIVATE
  engine_monetization
  engine_core
  raylib
  GTest::gtest_main
)

add_test(NAME engine_monetization_tests COMMAND engine_monetization_tests)
