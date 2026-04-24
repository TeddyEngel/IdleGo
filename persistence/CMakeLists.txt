cmake_minimum_required(VERSION 3.20)

add_library(engine_persistence STATIC
  src/MemoryPersistenceStorage.cpp
  src/FilePersistenceStorage.cpp
  src/WebPersistenceStorage.cpp
)

target_include_directories(engine_persistence PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(engine_persistence PUBLIC
  engine_core
)

target_compile_features(engine_persistence PUBLIC cxx_std_20)
