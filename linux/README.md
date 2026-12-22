# Native Arch Linux build

The native Linux build uses the same game and Gamebryo source as the reconstruction, compiled for x86-64 with Clang.
SDL3 handles windowing, input and audio; DXVK Native provides Direct3D 9 on Vulkan. Wine is not used to run the game.

## Dependencies

On Arch Linux:

```bash
sudo pacman -S --needed base-devel clang cmake ffmpeg flex bison git glslang ninja pkgconf python sdl3 spirv-headers vulkan-headers vulkan-icd-loader wine perl-json meson
```

The `wine` package supplies Windows SDK headers and WIDL used at compile time only. The executable runs natively
and does not need Wine. A working Vulkan driver for the GPU is required.

## Build

From the repository root:

```bash
./build.sh
```

This prepares the Gamebryo working tree, builds the pinned vkd3d-shader 2.2 and DXVK Native SDL3 v3.2.1 sources
locally, then builds the game with CMake and Ninja. No Docker or separate build environment is involved. Dependencies
and intermediate build products are kept under `build/`.

Arch currently ships vkd3d-shader 2.1, but the D3DX compatibility layer uses its 2.2 API, so the build compiles
the matching 2.2 source rather than linking the older system library.

Output: `build/linux/pirates64`.

Useful overrides:

```bash
BUILD_DIR=build/linux-asan CMAKE_ARGS=-DPIRATES_ASAN=ON ./build.sh
WINE_INCLUDE=/custom/wine/windows ./build.sh
```

The first invocation needs network access to clone the pinned dependency sources and their submodules. Later builds
reuse the checkouts and installed dependency libraries.

## Running

Run the executable with a working directory containing the original game's `Assets/` and `custom/` directories,
plus `pirates64_assets/`, `KeyMap_WASD.ini` and `KeyMap_Vim.ini` from `dist/`. The directory must be writable
because the game creates `Config.ini` there. The custom schemes use physical US/QWERTY key positions regardless of
the active desktop layout; text entry for names continues to use the active layout.

```bash
PIRATES_GAME_DIR=/path/to/game-data build/linux/pirates64
```

Saves are stored under `$PIRATES64_DOCUMENTS/My Games/<folder name>/`, defaulting to
`~/.local/share/pirates64/Documents`. Set `PIRATES64_DEBUG=1` to send diagnostics to stderr.

Controllers are handled by SDL3. Button mappings and options are documented in `docs/features/gamepad.md` and
`dist/README.txt`.
