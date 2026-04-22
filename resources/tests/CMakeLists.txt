add_executable(engine_resources_tests
  NullAudioManagerTests.cpp
  NullFontManagerTests.cpp
  NullRandomManagerTests.cpp
)

target_link_libraries(engine_resources_tests PRIVATE
  engine_resources
  GTest::gtest_main
)

target_include_directories(engine_resources_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/include
)

include(GoogleTest)
gtest_discover_tests(engine_resources_tests)
