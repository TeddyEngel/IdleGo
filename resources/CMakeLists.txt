cmake_minimum_required(VERSION 3.20)

# Engine Resources Library - Asset management (depends on core + raylib)
add_library(engine_resources STATIC
  src/TextureResource.cpp
  src/FontResource.cpp
  src/ScissorStack.cpp
  src/TextureManager.cpp
  src/FontManager.cpp
  src/AudioManager.cpp
  src/RandomManager.cpp
  src/InputState.cpp
)

target_include_directories(engine_resources PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/include
)

# Dependencies
target_link_libraries(engine_resources PUBLIC
  engine_core
  raylib
)

target_compile_features(engine_resources PUBLIC cxx_std_20)
