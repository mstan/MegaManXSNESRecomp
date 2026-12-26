#pragma once
#include <stdbool.h>
#include <stddef.h>
#include "rom_identity.h"

#ifdef __cplusplus
extern "C" {
#endif
/* Command line for launchers and scripts, on top of the shared host's:
 *   --game <path>    the ROM, checked before anything opens. A copy this build
 *   --game=<path>    can't run ends with MMX_EXIT_WRONG_ROM and the reason.
 *   --x2-rom=<path>  the X2 / X3 USA ROMs the Mods screen asks for. They stand
 *   --x3-rom=<path>  in for that screen's choice, and are checked there.
 *
 * RECOMPLAUNCHER_DATA names the folder an external launcher keeps this game's
 * files in. When it is an absolute path, settings, saves, key bindings, mod
 * choices and caches live there instead of beside the executable, and the
 * shipped mod packages are copied in. Relative paths in the command line then
 * start from that folder too, except the ROM paths above. On Linux, logs and
 * the other files the shared host keeps beside the program go there too.
 *
 * With none of these, nothing here changes what the game does. */
enum { MMX_EXIT_WRONG_ROM = 20, MMX_EXIT_NO_DATA_FOLDER = 21 };

typedef struct MmxLauncherRom {
  const SnesRomRevision *revisions;
  int num_revisions;
  const char *sha256_hex;
  const char *display_name;
  const char *help;
} MmxLauncherRom;

/* Rewrites the arguments into the ones the shared host knows. Returns 0 to go
 * on, or the exit code to end with. */
int MmxLauncherPrepare(int *argc, char ***argv, const MmxLauncherRom *rom,
                       const char *default_config);
/* Hands --x2-rom / --x3-rom to the mods. Call once the catalog is loaded. */
void MmxLauncherApplySourceRoms(void);
/* Absolute path of a file the game writes: in the launcher's data folder, or
 * beside the executable. */
bool MmxHostDataPath(const char *leaf, char *out, size_t size);
/* The shared launcher also writes rom.cfg beside the running program, whatever
 * APPIMAGE says. Where it goes instead, or NULL to leave it alone. */
const char *MmxLauncherRomCache(void);
/* Before the host restarts itself: the next process finds the program again. */
void MmxLauncherShutdown(void);
#ifdef __cplusplus
}
#endif
