#include "mod_runtime.h"
#include "mmx_replay.h"
#include <stdlib.h>
#include "mmx_hitbox_overlay.h"

/* Gameplay Diagnostics: the visible, default-on recording switch for the
 * shared snesrecomp replay session. Its package keeps the historical id
 * (megaman-x.developer.tier2-diagnostics) so players' saved choices persist. */
static void mmx_diagnostics_reset(void) {
  MmxReplaySetRecording(false);
  MmxHitboxOverlaySetEnabled(false);
}

/* Netplay diagnostics ride on the same switch: snesrecomp writes
 * saves/netplay/net_diag.jsonl (transport, ICE state, host/STUN/TURN path,
 * selected candidates, admit stalls) when SNES_NET_DIAG is set. It reads the
 * variable once, on the first netplay frame, so it is left set for the rest
 * of the process: a netplay plan that drops this mod still logs the match it
 * was enabled for. An explicit SNES_NET_DIAG is never overridden. */
static void mmx_enable_netplay_diagnostics(void) {
  const char *existing = getenv("SNES_NET_DIAG");
  if (existing && existing[0]) return;
#ifdef _WIN32
  _putenv_s("SNES_NET_DIAG", "1");
#else
  setenv("SNES_NET_DIAG", "1", 0);
#endif
}

static void mmx_diagnostics_activate(void) {
  MmxReplaySetRecording(true);
  mmx_enable_netplay_diagnostics();
}
static void mmx_hitbox_overlay_activate(void) {
  MmxHitboxOverlaySetEnabled(true);
}

SNES_MOD_CONSTRUCTOR(mmx_register_diagnostics_plugin) {
  (void)snes_mod_register_reset_callback(mmx_diagnostics_reset);
  (void)snes_mod_register_activation_plugin(
      "megaman-x.tier2-diagnostics", mmx_diagnostics_activate);
  /* Reads RAM and the collision ROM, draws outlines, writes nothing. */
  (void)snes_mod_register_presentation_plugin(
      "megaman-x.hitbox-overlay", mmx_hitbox_overlay_activate);
}
