#include "snes/ppu_brightness.h"
/* The engine's ppu.c owns this option; the renderer-only tests and capture
 * tools link without it and use its default, the hardware rule. */
int g_ppu_brightness_truncate = 0;
