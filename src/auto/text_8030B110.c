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

#pragma exceptions on
u8 fn_8023F264(s32 index);
BOOL fn_8030B110(UnkStruct_8030B110* self, s32 id, const Vec3f* pos) {
    s32 x;
    s32 y;

    if (!fn_8023F264(self->mPlayerIndex) || id != self->unk_0x28C) {
        return FALSE;
    }
    if (id < 8) {
        return TRUE;
    }
    x = pos->x;
    if (x < self->mMinX || x > self->mMaxX) {
        return FALSE;
    }
    y = pos->y;
    if (y < self->mMinY || y > self->mMaxY) {
        return FALSE;
    }
    return TRUE;
}
