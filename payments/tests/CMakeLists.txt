add_executable(engine_payments_tests
  EntitlementModelTests.cpp
  PaymentManagerTests.cpp
)

target_link_libraries(engine_payments_tests PRIVATE
  engine_payments
  engine_core
  raylib
  GTest::gtest_main
)

target_include_directories(engine_payments_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/external/raylib/src
)

include(GoogleTest)
gtest_discover_tests(engine_payments_tests)
