add_executable(engine_core_tests
  BigNumberTests.cpp
  ColorUtilsTests.cpp
  FormatUtilsTests.cpp
  LogTests.cpp
  MathUtilsTests.cpp
  SignalTests.cpp
  StateMachineTests.cpp
  TimerTests.cpp
  TimeManagerTests.cpp
  TweenTests.cpp
  TweenSystemTests.cpp
)

target_link_libraries(engine_core_tests PRIVATE
  engine_core
  raylib
  GTest::gtest_main
)

target_include_directories(engine_core_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/external/raylib/src
)

include(GoogleTest)
gtest_discover_tests(engine_core_tests)
