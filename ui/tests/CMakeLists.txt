add_executable(engine_ui_tests
  ScrollViewTests.cpp
  TextUtilsTests.cpp
  ToastManagerTests.cpp
)

target_link_libraries(engine_ui_tests PRIVATE
  engine_ui
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(engine_ui_tests)
