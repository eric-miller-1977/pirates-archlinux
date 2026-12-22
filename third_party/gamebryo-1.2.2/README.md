# Gamebryo source subset

This directory contains the Gamebryo 1.2.2 source files that this project actually prepares and builds.

The retained source tree is intentionally limited to the ten libraries listed in `tools/gamebryo/port.py`:

- `CoreLibs/NiSystem`
- `CoreLibs/NiMain`
- `CoreLibs/NiAnimation`
- `CoreLibs/NiCollision`
- `CoreLibs/NiParticle`
- `CoreLibs/NiOldParticle`
- `CoreLibs/NiDX9Renderer`
- `ToolLibs/D3DShaderLibs/NSBShaderLib`
- `ToolLibs/D3DShaderLibs/NiBinaryShaderLib`
- `ToolLibs/D3DShaderLibs/NiD3DXEffectShaderLib`

`tools/gamebryo/port.py prepare` copies exactly these library directories into the build tree. Its project reader obtains source lists, definitions, and include directories from the Visual C++ project files inside the retained libraries. The 96-file `port.patch` also applies only to these directories.

The rest of the original SDK distribution (samples, tools, documentation, unrelated renderers/libraries, installers and bundled third-party utilities) is not part of this game's build and is not included here.

The original `source/license.txt` is retained. This is a reduced build input, not a complete redistributable Gamebryo SDK.
