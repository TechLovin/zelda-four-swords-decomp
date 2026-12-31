// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8030B110 {
    u8 unk_0x000[0x288];
    s32 mPlayerIndex; // 0x288
    s32 unk_0x28C;
    s32 unk_0x290;
    s32 unk_0x294;
    s32 unk_0x298;
    s32 unk_0x29C;
    s32 mMaxX; // 0x2A0
    s32 mMinX; // 0x2A4
    s32 mMaxY; // 0x2A8
    s32 mMinY; // 0x2AC
} UnkStruct_8030B110;
