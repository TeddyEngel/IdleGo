cmake_minimum_required(VERSION 3.20)

add_library(engine_monetization STATIC
  src/HardCurrencyManager.cpp
)

target_include_directories(engine_monetization PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/include
)

# Dependencies
target_link_libraries(engine_monetization PUBLIC
  engine_core
)

target_compile_features(engine_monetization PUBLIC cxx_std_20)

if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
