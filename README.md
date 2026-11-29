# PSPURP retro launcher (PSP)

Starts a RetroArch 1.21.0 PSP core with a ROM, the way RetroArch itself does
(`kernel_functions.prx` -> `sceKernelLoadExecVSHMs2`, key "game").

- `EBOOT.PBP` (make, pspdev): standalone loader, one per game folder. Reads
  `pspurp-launch.txt` (older cards: `rpgp-launch.txt`) next to it: `core=` or `kind=gba|gb|gbc|nes`, `rom=` (relative or ms0:/),
  `return=none|<EBOOT>`, optional `retroarch=` (default ms0:/PSP/GAME/RetroArch).
- `rpgp_launch.c/.h`: the shared chain-load code (the EasyRPG launcher has a copy in
  src/platform/psp/rpgp_launch.cpp).
- argv given to the core: `[0]` RetroArch EBOOT (its folder = cwd, CORES/, kernel_functions.prx),
  `[1]` ROM, `[2]` return EBOOT (only read by our patched cores).
- `retroarch/`: patch for frontend/drivers/platform_psp.c (v1.21.0) that execs argv[2] on
  Quit / HOME, and the script that builds gpsp, gambatte and quicknes with it.
