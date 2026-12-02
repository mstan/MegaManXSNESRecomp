/* Mega Man X's Gameplay Diagnostics adapter for the shared snesrecomp
 * recorder (runner/src/diagnostics/replay_session.c). It names what MMX
 * records: presentation/view settings per input and the co-op state hashed
 * with WRAM and VRAM after every execution. The visible Gameplay Diagnostics
 * mod (src/mods/mmx_diagnostics_plugin.c) is the recording switch. */
#include "mmx_replay.h"
#include "mmx_coop.h"
#include "mmx_coop_view.h"
#include "mmx_netplay.h"
#include "mmx_renderer.h"
#include "common_rtl.h"
#include "desktop/config.h"
#include "snes/snes.h"
#include <stdio.h>
#ifndef SNESRECOMP_GAME_BUILD_ID
#define SNESRECOMP_GAME_BUILD_ID "dev"
#endif
#include <string.h>
#ifndef MMX_VARIANT_JP
#define MMX_VARIANT_JP 0
#endif
#ifndef SNESRECOMP_BUILD_VERSION
#define SNESRECOMP_BUILD_VERSION "dev"
#endif
#ifndef MMX_SOURCE_REVISION
#define MMX_SOURCE_REVISION "dev"
#endif
#ifndef MMX_REPLAY_REVISION
#define MMX_REPLAY_REVISION MMX_SOURCE_REVISION
#endif
#ifndef MMX_REPLAY_ENGINE
#define MMX_REPLAY_ENGINE "unknown"
#endif
#ifndef MMX_REPLAY_TARGET
#define MMX_REPLAY_TARGET "unknown"
#endif

static bool enabled;
static int playback_width = 256;
static bool playback_view;
static MmxCoopState coop;
static uint8_t views[sizeof(MmxCoopViewWorldState) + sizeof(MmxCoopViewBoundsState)];

void MmxReplaySetRecording(bool on) { enabled = on; }
static bool recording_enabled(void) { return enabled; }

/* These settings may change mid-session. The viewport controls native
 * spawn/cull margins as well as art, so it is recorded with the inputs. */
static unsigned policy(void) {
  return g_config.widescreen | g_mmx_custom_renderer<<1 | g_config.new_renderer<<2 |
      g_config.no_sprite_limits<<3 | MmxCoopViewsIndependent()<<4 |
      rtl_apu_extended_frame_timing()<<5 | MmxCoopViewsActive()<<6 |
      (!MmxNetplayActive() && MmxCoopEnabled() && MmxCoopViewsLocalSplit())<<7;
}
static bool encode_settings(char *out, size_t capacity) {
  return snprintf(out, capacity, "%02x %d %d", policy(), g_mmx_custom_view.width,
                  MmxRendererGetPeerView()) < (int)capacity;
}
static const char *apply_settings(const char *fields) {
  unsigned flags; int width, peer; char tail;
  if (sscanf(fields, "%x %d %d %c", &flags, &width, &peer, &tail) != 3 || flags > 255 ||
      width < 256 || width > MMX_RENDER_MAX_WIDTH || (width & 1) || peer < -1 || peer > 1)
    return "invalid input/settings record";
  g_config.widescreen = (flags&1) != 0; g_mmx_custom_renderer = (flags&2) != 0;
  g_config.new_renderer = (flags&4) != 0; g_config.no_sprite_limits = (flags&8) != 0;
  MmxCoopViewsSetIndependent((flags&16) != 0); MmxCoopViewsSetActive((flags&64) != 0);
  MmxCoopViewsSetLocalSplit((flags&128) != 0);
  if (flags&32) RtlEnableExtendedFrameTiming();
  if (!!(flags&32) != rtl_apu_extended_frame_timing()) return "different frame timing mode";
  MmxRendererSetPeerView(peer);
  playback_width = width; playback_view = true;
  MmxReplayViewport(&g_mmx_custom_view.width, &g_mmx_custom_view.extra);
  return NULL;
}
void MmxReplayViewport(int *width, int *extra) {
  if (SnesReplaySessionPlaying() && playback_view) { *width = playback_width; *extra = (playback_width - 256) / 2; }
}

/* WRAM, the serialized co-op state, its camera/view state, VRAM. */
static void frame_parts(SnesReplayPart parts[4]) {
  coop = MmxCoopGetState();
  MmxCoopViewWorldState world = MmxCoopViewsGetWorldState();
  MmxCoopViewBoundsState bounds = MmxCoopViewsGetBoundsState();
  memcpy(views, &world, sizeof(world));
  memcpy(views + sizeof(world), &bounds, sizeof(bounds));
  parts[0] = (SnesReplayPart){g_ram, 0x20000};
  parts[1] = (SnesReplayPart){&coop, sizeof(coop)};
  parts[2] = (SnesReplayPart){views, bounds.valid || bounds.camera_valid ? sizeof(views) : sizeof(world)};
  parts[3] = (SnesReplayPart){g_ppu->vram, sizeof(g_ppu->vram)};
}

const SnesReplaySessionGame kMmxReplaySession = {
  .tag = "mmx", .env_prefix = "MMX", .magic = "MMXREPLAY", .format = 4,
  .build = SNESRECOMP_GAME_BUILD_ID,
#if MMX_VARIANT_JP
  .fallback_folder = "RockmanXSNESRecomp",
#else
  .fallback_folder = "MegaManXSNESRecomp",
#endif
  .snapshot_limit = 2 * 1024 * 1024,
  .recording_enabled = recording_enabled,
  .encode_settings = encode_settings, .apply_settings = apply_settings,
  .frame_parts = frame_parts,
};
