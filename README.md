# IdleGo

A C++20 engine for idle and incremental games, built on raylib. It runs on desktop and on the web through Emscripten.

## Modules

Each module is a static library with its own `include/` directory.

| Target | Directory | Contents |
|--------|-----------|----------|
| `engine_core` | `core/` | BigNumber, Timer, TweenSystem, Signal, EventBus, StateMachine, ObjectPool, FormatUtils, MathUtils, LocalizationManager, logging |
| `engine_resources` | `resources/` | Texture, font and shader managers, texture atlases, animations |
| `engine_audio` | `audio/` | Audio manager with music, SFX, UI and ambient channels |
| `engine_net` | `net/` | HTTP client interface with web and desktop implementations |
| `engine_monetization` | `monetization/` | Hard currency, entitlements, Stripe payment provider and platform bridges |
| `engine_ui` | `ui/` | Element tree, panels, buttons, scroll views, sliders, toasts, particles, nine-slice |
| `engine_persistence` | `persistence/` | Storage interface with file, memory and browser localStorage backends |

## Dependencies

The dependencies are committed in `third_party/`, so a plain clone builds offline with nothing downloaded at configure time.

| Dependency | Version | License |
|------------|---------|---------|
| raylib | commit `29b9c050` (`src/` and its CMake files only) | zlib |
| nlohmann/json | 3.11.3, single header | MIT |
| GoogleTest | commit `73a63ea0` | BSD-3-Clause |

To update one, replace its folder in `third_party/` with the new upstream files and update this table.

If the parent project already defines `raylib`, `nlohmann_json::nlohmann_json` or `GTest::gtest_main` before adding IdleGo, IdleGo uses that target instead of its own copy.

## Using it in a game

Add IdleGo as a submodule and include it from your `CMakeLists.txt`:

```cmake
set(IDLEGO_PROVIDE_GTEST ON)  # only if the game's own tests need GTest::gtest_main
add_subdirectory(external/IdleGo)

target_link_libraries(game PRIVATE
  engine_core
  engine_resources
  engine_audio
  engine_net
  engine_monetization
  engine_ui
  engine_persistence
)
```

Include directories propagate through the targets, so the game doesn't need to list them.

## Building and testing

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Tests build by default when IdleGo is the top-level project. When it's added as a subdirectory they are off; set `-DIDLEGO_BUILD_TESTS=ON` to build them anyway.

## License

MIT. See [LICENSE](LICENSE).
