cmake_minimum_required(VERSION 3.20)

add_library(engine_core STATIC
  src/BigNumber.cpp
  src/ColorUtils.cpp
  src/Timer.cpp
  src/Tween.cpp
  src/TweenSystem.cpp
  src/FormatUtils.cpp
  src/MathUtils.cpp
  src/RandomManager.cpp
  src/LocalizationManager.cpp
  src/TimeManager.cpp
)

target_include_directories(engine_core PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Dependencies
target_link_libraries(engine_core PUBLIC
  nlohmann_json::nlohmann_json
  raylib
)

target_compile_features(engine_core PUBLIC cxx_std_20)

if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
