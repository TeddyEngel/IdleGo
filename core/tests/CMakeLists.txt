add_executable(engine_core_tests
  BigNumberTests.cpp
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

include(GoogleTest)
gtest_discover_tests(engine_core_tests)
