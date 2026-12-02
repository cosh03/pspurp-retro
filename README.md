<p align="center"><a href="https://github.com/cosh03/pspurp"><img src="https://raw.githubusercontent.com/cosh03/pspurp/main/assets/brand/pspurp-logo-horizontal-2x.png" width="568" alt="PSPURP – PSP Ultimate Revival Project"></a></p>

# PSPURP – Retro Launcher (RetroArch on PSP)

**GBA, Game Boy, Game Boy Color and NES on PSP via RetroArch: a tiny loader EBOOT plus patched RetroArch 1.21.0
PSP cores (gpSP, Gambatte, QuickNES) that return to the PSPURP launcher when you quit – custom firmware PSP
homebrew.**

Website: https://pspurp.quire-studio.com · App: [cosh03/pspurp](https://github.com/cosh03/pspurp)

## What it is

RetroArch's PSP port starts a core with a ROM through `kernel_functions.prx` → `sceKernelLoadExecVSHMs2`
(key "game"), but stock cores can only quit to the XMB. This repo adds the missing pieces for PSPURP:

- `EBOOT.PBP` (`main.c`, ~150 KB): a standalone loader, one per game folder, so a single ROM can have its own
  XMB icon. It reads `pspurp-launch.txt` next to it: `core=` or `kind=gba|gb|gbc|nes`, `rom=` (relative or `ms0:/`),
  `return=none|<EBOOT>`, optional `retroarch=` (default `ms0:/PSP/GAME/RetroArch`).
- `pspurp_launch.c/.h`: the shared chain-load code (the EasyRPG player has a copy in
  `src/platform/psp/pspurp_launch.cpp`).
- argv given to the core: `[0]` RetroArch EBOOT (its folder = cwd, `CORES/`, `kernel_functions.prx`), `[1]` ROM,
  `[2]` return EBOOT (only read by our patched cores).
- `retroarch/`: patches for RetroArch v1.21.0 and the script that builds gpSP, Gambatte and QuickNES with them:
  - `pspurp-return.patch` (`frontend/drivers/platform_psp.c`): Quit starts `argv[2]` (the launcher); HOME → Quit
    goes to the XMB.
  - `pspurp-audio.patch` (`audio/drivers/psp_audio.c`): DC-blocking filter so the PSP's volume keys and mute apply
    at once (the PSP changes volume only at a zero crossing; Gambatte's DAC offset avoids them).
  - `pspurp-quit.patch` (`runloop.c`): hold L+R+Start to quit (normal quit path: SRAM saved, then `argv[2]`).

The PSPURP app downloads the official RetroArch 1.21.0 PSP package (pinned, checksum-verified), adds these cores
and merges a few settings; the launcher lists ROMs next to the other systems.

## Part of PSPURP

PSPURP (PSP Ultimate Revival Project) turns a custom-firmware PSP into a home for indie and retro games: the
desktop app imports games, converts them for the PSP and syncs them to the Memory Stick; the PSP side is a cover
launcher plus one player per engine. Website: **https://pspurp.quire-studio.com**

| Component | Repo |
|---|---|
| Desktop app (Windows/Linux) | [cosh03/pspurp](https://github.com/cosh03/pspurp) |
| PSP cover launcher | [cosh03/pspurp-launcher](https://github.com/cosh03/pspurp-launcher) |
| HOME-menu plugin (PRO/ARK) | [cosh03/pspurp-menu](https://github.com/cosh03/pspurp-menu) |
| RPG Maker 2000/2003 (EasyRPG Player fork) | [cosh03/pspurp-easyrpg, branch psp-pspurp](https://github.com/cosh03/pspurp-easyrpg/tree/psp-pspurp) |
| PICO-8 (FAKE-08 fork) | [cosh03/pspurp-pico8, branch psp](https://github.com/cosh03/pspurp-pico8/tree/psp) |
| TIC-80 | [cosh03/pspurp-tic80](https://github.com/cosh03/pspurp-tic80) |
| LÖVE (love2d) | [cosh03/pspurp-love](https://github.com/cosh03/pspurp-love) |
| Bitsy | [cosh03/pspurp-bitsy](https://github.com/cosh03/pspurp-bitsy) |
| Adventure Game Studio (AGS fork) | [cosh03/pspurp-ags, branch psp](https://github.com/cosh03/pspurp-ags/tree/psp) |
| GBA/GB/GBC/NES via RetroArch | [cosh03/pspurp-retro](https://github.com/cosh03/pspurp-retro) |
| PSPLink fork (USB debugging) | [cosh03/pspurp-psplink, branch pspurp](https://github.com/cosh03/pspurp-psplink/tree/pspurp) |
| Community backend | [cosh03/pspurp-community](https://github.com/cosh03/pspurp-community) |

Most people never build this repo themselves: the [PSPURP app](https://github.com/cosh03/pspurp/releases) ships a
tested binary and installs it on the Memory Stick.

## Status and compatibility

- **Real hardware:** launching and returning to the launcher works on a PSP Street E1000 with GBA, GB/GBC
  and NES games.
- RetroArch **1.21.0** is required: the 1.22.x PSP package lacks `kernel_functions.prx`, so cores cannot be
  chain-loaded on a real PSP.
- GBA (gpSP) sound can stutter in demanding games; that happens with the stock core too. Keep RetroArch's
  `audio_out_rate = 48000`; the app disables `gpSP.opt` because one of its options silenced audio on hardware.
- Core sources are pinned to the commits before the official 1.21.0 PSP build (2025-04-30); current gpSP master
  shows garbage on the PSP. Cores are built with pspdev v20230818 (GCC 11.2), like the official ones.
- PPSSPP cannot test RetroArch content loading (LoadExec restarts the emulator), so the chain is tested on hardware.

## Building

Requirements: the [pspdev toolchain](https://github.com/pspdev/pspdev).

```sh
make                         # the loader EBOOT.PBP
R=/path/to/workdir retroarch/build-cores.sh   # patched cores into $R/out/cores (CORES="gpsp" limits the set)
```

`build-cores.sh` expects clones of [RetroArch](https://github.com/libretro/RetroArch) (tag v1.21.0),
[gpsp](https://github.com/libretro/gpsp), [gambatte-libretro](https://github.com/libretro/gambatte-libretro) and
[QuickNES_Core](https://github.com/libretro/QuickNES_Core) under `$R`, and pspdev v20230818 in `$R/../tc2023/pspdev`
(or set `PSPDEV`). `NOPATCH=1` builds the unpatched cores for comparison.

## Based on / credits

- [**RetroArch**](https://github.com/libretro/RetroArch) by the libretro team (GPL-3.0) – frontend, PSP port and
  `kernel_functions.prx`.
- [**gpSP**](https://github.com/libretro/gpsp) (GBA, GPL-2.0), [**Gambatte**](https://github.com/libretro/gambatte-libretro)
  (GB/GBC, GPL-2.0), [**QuickNES**](https://github.com/libretro/QuickNES_Core) (NES, LGPL-2.1) – libretro cores;
  see each upstream repository for authors and exact licence terms.
- [pspdev / PSPSDK](https://github.com/pspdev/pspsdk).

No BIOS files or ROMs are included or downloaded; use games you own or free homebrew.

## License

The loader and scripts are MIT ([LICENSE](LICENSE)), Copyright (c) 2026 PSPURP contributors. The RetroArch patches in `retroarch/` are GPL-3.0, like
RetroArch; built cores keep their own licences.
