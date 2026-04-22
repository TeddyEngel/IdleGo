cmake_minimum_required(VERSION 3.20)

add_library(engine_ui STATIC
  src/Element.cpp
  src/ToastManager.cpp
  src/UI/Panel.cpp
  src/UI/Label.cpp
  src/UI/Button.cpp
  src/UI/TextButton.cpp
  src/UI/ImageView.cpp
  src/UI/GridPanel.cpp
  src/UI/ScrollView.cpp
  src/UI/LoadingBar.cpp
  src/UI/FloatingText.cpp
  src/UI/FloatingTextHelper.cpp
  src/UI/TextUtils.cpp
  src/UI/ShakeEffect.cpp
  src/UI/ParticleEmitter.cpp
  src/UI/DragDropBehavior.cpp
)

target_include_directories(engine_ui PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/include
)

# Dependencies
target_link_libraries(engine_ui PUBLIC
  engine_core
  engine_resources
  raylib
)

target_compile_features(engine_ui PUBLIC cxx_std_20)

if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
