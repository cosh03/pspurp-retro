/* PSPURP retro loader: one XMB icon per ROM game.
 * Reads pspurp-launch.txt (else the pre-rename rpgp-launch.txt) next to this EBOOT and chain-loads the RetroArch core.
 *   core=gpsp | gambatte | quicknes | fceumm   (or kind=gba|gb|gbc|nes)
 *   rom=game.gba                  (relative to this folder, or ms0:/...)
 *   return=none                   (or an EBOOT path to start when RetroArch quits)
 *   retroarch=ms0:/PSP/GAME/RetroArch   (optional) */
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <stdio.h>
#include <string.h>
#include "rpgp_launch.h"

PSP_MODULE_INFO("PSPURPRetro", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);
PSP_HEAP_SIZE_KB(256);

static char dir[256], core[64], kind[16], rom[256], ret[256], ra[256], err[768];

static void trim(char *s) {
	char *e = s + strlen(s);
	while (e > s && (e[-1] == '\n' || e[-1] == '\r' || e[-1] == ' ' || e[-1] == '\t')) *--e = 0;
}

/* word-wrap at 64 columns with a 2-column margin ('\n' = new line) */
static void print_wrapped(const char *m, int y) {
	char word[80];
	int x = 2;
	pspDebugScreenSetXY(2, y);
	while (*m) {
		if (*m == '\n') { y++; x = 2; pspDebugScreenSetXY(x, y); m++; continue; }
		if (*m == ' ') { if (x > 2) { pspDebugScreenPrintf(" "); x++; } m++; continue; }
		int n = 0;
		while (m[n] && m[n] != ' ' && m[n] != '\n' && n < 63) n++;
		memcpy(word, m, n); word[n] = 0; m += n;
		if (x + n > 66 && x > 2) { y++; x = 2; pspDebugScreenSetXY(x, y); }
		pspDebugScreenPrintf("%s", word); x += n;
	}
}

static void fail(const char *msg) {
	SceCtrlData pad;
	unsigned old = 0xFFFFFFFF;
	pspDebugScreenInit();
	pspDebugScreenSetBackColor(0x00302010);
	pspDebugScreenSetTextColor(0x00FFFFFF);
	pspDebugScreenClear();
	pspDebugScreenSetXY(2, 3);
	pspDebugScreenPrintf("PSPURP - the game could not start");
	print_wrapped(msg, 6);
	pspDebugScreenSetXY(2, pspDebugScreenGetY() + 3);
	pspDebugScreenPrintf("Press any button to go back.");
	sceCtrlSetSamplingCycle(0);
	sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);
	for (;;) { /* wait for a fresh press (ignore the button that started us) */
		sceCtrlReadBufferPositive(&pad, 1);
		if (pad.Buttons & ~old & 0xFFFF) break;
		old = pad.Buttons;
	}
	sceKernelExitGame();
}

int main(int argc, char **argv) {
	char line[300], path[300];
	FILE *f;
	strncpy(dir, argc > 0 ? argv[0] : "", sizeof dir - 1);
	char *slash = strrchr(dir, '/');
	if (slash) *slash = 0;
	snprintf(path, sizeof path, "%s/pspurp-launch.txt", dir);
	if (!(f = fopen(path, "r"))) {
		char old[300]; /* pre-rename name */
		snprintf(old, sizeof old, "%s/rpgp-launch.txt", dir);
		f = fopen(old, "r");
	}
	if (!f) {
		snprintf(err, sizeof err, "The settings file is missing:\n%s\n\nAdd the game again with PSPURP on your computer.", path);
		fail(err);
	}
	while (fgets(line, sizeof line, f)) {
		char *eq = strchr(line, '=');
		trim(line);
		if (!eq || line[0] == '#') continue;
		*eq = 0;
		const char *v = eq + 1;
		if (!strcmp(line, "core")) snprintf(core, sizeof core, "%s", v);
		else if (!strcmp(line, "kind")) snprintf(kind, sizeof kind, "%s", v);
		else if (!strcmp(line, "rom")) {
			if (strchr(v, ':')) snprintf(rom, sizeof rom, "%s", v);
			else snprintf(rom, sizeof rom, "%s/%s", dir, v);
		}
		else if (!strcmp(line, "return")) snprintf(ret, sizeof ret, "%s", v);
		else if (!strcmp(line, "retroarch")) snprintf(ra, sizeof ra, "%s", v);
	}
	fclose(f);
	if (!core[0] && rpgp_core_for_kind(kind)) snprintf(core, sizeof core, "%s", rpgp_core_for_kind(kind));
	rpgp_chain_core(ra, core, rom, ret, err, sizeof err);
	fail(err);
	return 0;
}
