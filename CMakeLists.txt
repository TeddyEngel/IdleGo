cmake_minimum_required(VERSION 3.20)
project(IdleGo LANGUAGES C CXX)

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
  set(IDLEGO_IS_TOP_LEVEL ON)
else()
  set(IDLEGO_IS_TOP_LEVEL OFF)
endif()

if(IDLEGO_IS_TOP_LEVEL AND NOT EMSCRIPTEN)
  set(IDLEGO_BUILD_TESTS_DEFAULT ON)
else()
  set(IDLEGO_BUILD_TESTS_DEFAULT OFF)
endif()
option(IDLEGO_BUILD_TESTS "Build IdleGo engine unit tests" ${IDLEGO_BUILD_TESTS_DEFAULT})

if(IDLEGO_IS_TOP_LEVEL)
  set(CMAKE_CXX_STANDARD 20)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

  find_program(CCACHE_PROGRAM ccache)
  if(CCACHE_PROGRAM)
    set(CMAKE_C_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
    set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
  endif()
endif()

# -----------------------------
# Dependencies
# -----------------------------
# A consuming project may already provide raylib, nlohmann_json or GoogleTest
# (e.g. as submodules). Only fetch what is missing.
include(FetchContent)

if(NOT TARGET nlohmann_json::nlohmann_json)
  FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
  )
  FetchContent_MakeAvailable(json)
endif()

if(NOT TARGET raylib)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
  set(USE_EXTERNAL_GLFW OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/29b9c050c78b14afaddf0087d8f70f3f6d7c80f1.tar.gz
  )
  FetchContent_MakeAvailable(raylib)
endif()

if(IDLEGO_BUILD_TESTS)
  enable_testing()
  if(NOT TARGET GTest::gtest_main)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
      googletest
      URL https://github.com/google/googletest/archive/73a63ea05dc8ca29ec1d2c1d66481dd0de1950f1.tar.gz
    )
    FetchContent_MakeAvailable(googletest)
  endif()
endif()

# -----------------------------
# Engine modules
# -----------------------------
add_subdirectory(core)
add_subdirectory(resources)
add_subdirectory(audio)
add_subdirectory(net)
add_subdirectory(monetization)
add_subdirectory(ui)
add_subdirectory(persistence)
