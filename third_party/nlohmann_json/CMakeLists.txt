# nlohmann/json 3.11.3, single-header release (json.hpp from the GitHub release assets).
add_library(nlohmann_json INTERFACE)
add_library(nlohmann_json::nlohmann_json ALIAS nlohmann_json)

target_include_directories(nlohmann_json SYSTEM INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(nlohmann_json INTERFACE cxx_std_11)
