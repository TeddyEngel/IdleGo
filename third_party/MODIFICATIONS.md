# Changes to the vendored sources

The code in this folder matches upstream except for the changes below. Each
library's license file is unchanged. raylib and GLFW are zlib licensed, which
requires altered sources to be marked, and this file does that.

None of the changes affect behavior. Reapply them after updating a dependency.

## Email addresses removed from comments

Author names, years and license text are kept. Only the email addresses are removed.

- `raylib/src/external/glfw/src/`: the `Copyright` lines for M374LX and Jonas Ådahl in
  `cocoa_init.m`, `cocoa_monitor.m`, `linux_joystick.h`, `null_window.c`, `platform.c`,
  `win32_init.c`, `win32_window.c`, `wl_init.c`, `wl_monitor.c`, `wl_platform.h`,
  `wl_window.c`, `x11_init.c`, `x11_window.c` and `xkb_unicode.h`
- `raylib/src/external/`: the author lines in `dr_flac.h`, `dr_mp3.h`, `dr_wav.h`,
  `miniaudio.h`, `jar_mod.h` and `jar_xm.h`
- `googletest/googletest/test/`: the `Author` lines in `gtest_list_output_unittest_.cc`
  and `gtest_skip_test.cc`

## Comments and help text reworded

- Comments that described private structs and fields as restricted to the
  library now call them "implementation details" in
  `nlohmann_json/include/nlohmann/json.hpp`, `dr_flac.h`, `dr_mp3.h`, `dr_wav.h`, `miniaudio.h`, `stb_rect_pack.h`, `raylib/src/raudio.c`,
  `raylib/src/raylib.h`, `raylib/src/rlgl.h` and the
  `internal_run_death_test` flag description in `googletest/googletest/src/gtest-death-test.cc`
- Wording about which events and exceptions get reported, in
  `glfw/src/x11_window.c` (XIM comment),
  `googlemock/include/gmock/gmock-matchers.h` (comment) and the
  `--gtest_catch_exceptions` help text in `googletest/googletest/src/gtest.cc`
- `raylib/src/external/miniaudio.h`: the comment about the missing sample rate argument
  in the PCM ring buffer setup

## Code

- `raylib/src/external/RGFW.h`: the MSVC `#pragma warning( disable : ... )` line that
  listed three warning numbers is split into one pragma per warning. MSVC disables the
  same warnings either way.
