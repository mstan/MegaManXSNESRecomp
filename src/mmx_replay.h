#pragma once
#include <stdbool.h>
#include "diagnostics/replay_session.h"

/* Mega Man X's Gameplay Diagnostics descriptor for the shared recorder.
 * Host-only diagnostics: never part of guest saves or rollback state. */
extern const SnesReplaySessionGame kMmxReplaySession;
/* The visible Gameplay Diagnostics mod's choice (MMX_REPLAY_RECORD=0/1 overrides). */
void MmxReplaySetRecording(bool enabled);
/* During playback, the recorded custom-renderer viewport. */
void MmxReplayViewport(int *width, int *extra);
