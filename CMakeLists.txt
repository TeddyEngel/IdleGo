cmake_minimum_required(VERSION 3.25)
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
# All dependencies are vendored in third_party/, so configuring never touches
# the network. A parent project that already defines one of these targets
# keeps its own copy.
option(IDLEGO_PROVIDE_GTEST
  "Add the vendored GoogleTest so the parent project can link GTest::gtest_main"
  OFF)

if(NOT TARGET nlohmann_json::nlohmann_json)
  add_subdirectory(third_party/nlohmann_json)
endif()

if(NOT TARGET raylib)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
  set(USE_EXTERNAL_GLFW OFF CACHE BOOL "" FORCE)
  add_subdirectory(third_party/raylib)
endif()

if(IDLEGO_BUILD_TESTS OR IDLEGO_PROVIDE_GTEST)
  enable_testing()
  if(NOT TARGET GTest::gtest_main)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    add_subdirectory(third_party/googletest)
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
