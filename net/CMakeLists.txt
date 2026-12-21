cmake_minimum_required(VERSION 3.20)

add_library(engine_net STATIC
  src/WebHttpClient.cpp
  src/DesktopHttpClient.cpp
)

target_include_directories(engine_net PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(engine_net PUBLIC cxx_std_20)

if(IDLEGO_BUILD_TESTS)
  add_subdirectory(tests)
endif()
