cmake_minimum_required(VERSION 3.20)

add_library(engine_payments STATIC
  src/PaymentManager.cpp
  src/stripe/StripePaymentProvider.cpp
  src/stripe/PaymentBackendClient.cpp
  src/stripe/bridges/WebPaymentBridge.cpp
  src/stripe/bridges/DesktopPaymentBridge.cpp
)

target_include_directories(engine_payments PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Dependencies
target_link_libraries(engine_payments PUBLIC
  engine_core
  engine_net
  nlohmann_json::nlohmann_json
)

target_compile_features(engine_payments PUBLIC cxx_std_20)

if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
