#pragma once
#include "snes/tile_pattern.h"
static const SnesTileEquality kMmxDoorEqual[] = {
    {1,0,0x4000}, {3,2,0x4000}, {5,4,0x4000}, {6,4,0x8000},
    {7,4,0xc000}, {8,2,0x8000}, {9,3,0x8000}, {10,0,0x8000}, {11,1,0x8000},
};
static const SnesTileDifference kMmxDoorDifferent[] = {
    {0,2,1023}, {4,0,1023}, {4,2,1023},
};
static const SnesTilePattern kMmxDoorPattern = {
    2,6,9,3,kMmxDoorEqual,kMmxDoorDifferent
};
static inline bool MmxDoorBody(const uint16_t words[3][4]) {
  return SnesTilePatternMatch(&kMmxDoorPattern, &words[0][0]);
}
