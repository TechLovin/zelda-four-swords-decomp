// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8030B084 {
    u8 unk_0x000[0x288];
    s32 mPlayerIndex; // 0x288
    s32 unk_0x28C;
    s32 unk_0x290;
    s32 unk_0x294;
} UnkStruct_8030B084;

u8 fn_8030B084(UnkStruct_8030B084* self, s32 id, const Vec3f* pos) {
    s32 x;
    s32 y;

    if (id < 8 || id != self->unk_0x28C) {
        return FALSE;
    }
    x = pos->x;
    if (x < self->unk_0x290 || x > self->unk_0x290 + 240) {
        return FALSE;
    }
    y = pos->y;
    if (y < self->unk_0x294 || y > self->unk_0x294 + 160) {
        return FALSE;
    }
    return TRUE;
}
