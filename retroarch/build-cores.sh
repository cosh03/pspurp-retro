#!/bin/bash
# builds RetroArch 1.21.0 PSP cores (gpsp, gambatte, quicknes) with the PSPURP return, audio and quit-combo patches
# (NOPATCH=1 builds them unpatched, CORES="gpsp" limits the set). Runs on the server or the build host.
# R = RetroArch work dir (clones, patches, out/): $R, else RA_WORK from the untracked local.env at the repo root
# (see local.env.example), else <repo>/work.
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd); [ -f "$ROOT/local.env" ] && . "$ROOT/local.env"
R=${R:-${RA_WORK:-$ROOT/work}}
# Toolchain = pspdev v20230818 (GCC 11.2.0), the same GCC as the official 1.21.0 PSP cores
# (their .comment says "GCC: (GNU) 11.2.0"); pspdev 2026 (GCC 15.2) made gpsp 9.5% larger.
export PSPDEV=${PSPDEV:-$R/../tc2023/pspdev}; export PATH=$PSPDEV/bin:$PATH
cd $R/RetroArch
git checkout -q frontend/drivers/platform_psp.c audio/drivers/psp_audio.c runloop.c
# pspurp-return.patch: argv[2] = EBOOT to start on quit. pspurp-audio.patch: DC-blocking filter so the PSP's
# volume keys / mute apply at once (the PSP changes volume only at a zero crossing; Gambatte's DAC offset avoids them).
# pspurp-quit.patch: L+R+Start quits at once (normal quit path: SRAM saved, then argv[2]).
[ -n "$NOPATCH" ] || { patch -p0 -s frontend/drivers/platform_psp.c < $R/pspurp-return.patch
                       patch -p0 -s audio/drivers/psp_audio.c < $R/pspurp-audio.patch
                       patch -p0 -s runloop.c < $R/pspurp-quit.patch; }
make -C bootstrap/psp1/kernel_functions_prx clean >/dev/null; make -C bootstrap/psp1/kernel_functions_prx > $R/kprx.log 2>&1 || { tail $R/kprx.log; exit 1; }
mkdir -p $R/out/cores
# Core sources pinned to the last commits before the official 1.21.0 PSP build (2025-04-30):
# gpsp master (2026) shows only garbage on PSP (PPSSPP), this one runs Goodboy Galaxy.
# (clones: github.com/libretro/{gpsp,gambatte-libretro,QuickNES_Core}, RetroArch at tag v1.21.0)
git -C $R/gpsp checkout -q b0d5d27
git -C $R/gambatte-libretro checkout -q b285b08
git -C $R/QuickNES_Core checkout -q dbf19f7
cp kernel_functions.prx $R/out/
build_core() { # name dir makefile
  ( cd $R/$2 && nice -n 19 make -f $3 platform=psp1 -j4 > $R/$1-core.log 2>&1 ) || { tail -20 $R/$1-core.log; exit 1; }
  cp $R/$2/$1_libretro_psp1.a libretro_psp1.a
  make -f Makefile.psp1 clean >/dev/null 2>&1 || true
  nice -n 19 make -f Makefile.psp1 -j4 > $R/$1-ra.log 2>&1 || { grep -m10 -E 'error|undefined' $R/$1-ra.log; tail -5 $R/$1-ra.log; exit 1; }
  mv EBOOT.PBP $R/out/cores/$1_libretro.PBP; cp retroarchpsp.elf $R/out/$1-symbols.elf 2>/dev/null || true; ls -la $R/out/cores/$1_libretro.PBP
}
for c in ${CORES:-gpsp gambatte quicknes}; do
  case $c in gpsp) build_core gpsp gpsp Makefile;; gambatte) build_core gambatte gambatte-libretro Makefile;; quicknes) build_core quicknes QuickNES_Core Makefile;; esac
done
