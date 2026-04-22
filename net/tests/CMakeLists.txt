add_executable(engine_net_tests
  HttpResponseTests.cpp
  DesktopHttpClientTests.cpp
)

target_link_libraries(engine_net_tests PRIVATE
  engine_net
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(engine_net_tests)
