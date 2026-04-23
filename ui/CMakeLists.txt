cmake_minimum_required(VERSION 3.20)

add_library(engine_ui STATIC
  src/Element.cpp
  src/ToastManager.cpp
  src/InputState.cpp
  src/ScissorStack.cpp
  src/Panel.cpp
  src/Label.cpp
  src/Button.cpp
  src/TextButton.cpp
  src/ImageView.cpp
  src/GridPanel.cpp
  src/ScrollView.cpp
  src/LoadingBar.cpp
  src/FloatingText.cpp
  src/FloatingTextHelper.cpp
  src/TextUtils.cpp
  src/ShakeEffect.cpp
  src/ParticleEmitter.cpp
  src/DragDropBehavior.cpp
  src/Slider.cpp
  src/Checkbox.cpp
  src/RadioButton.cpp
  src/NineSlice.cpp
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
