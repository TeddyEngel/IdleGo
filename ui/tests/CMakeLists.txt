add_executable(engine_ui_tests
  ScrollViewTests.cpp
  TextUtilsTests.cpp
  ToastManagerTests.cpp
)

target_link_libraries(engine_ui_tests PRIVATE
  engine_ui
  GTest::gtest_main
)

target_include_directories(engine_ui_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/include
)

include(GoogleTest)
gtest_discover_tests(engine_ui_tests)
