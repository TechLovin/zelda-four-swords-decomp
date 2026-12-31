// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

extern const f32 lbl_8053EF60; /* 1.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline UnkEffect* spawnEffect(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4) {
    return fn_8013CC50(layer, pos, id, arg3, arg4, NULL, NULL, 1, lbl_8053EF60);
}

void fn_801CB4A4(s32 arg0, const Vec3f* pos, s32 arg2, s32 arg3) {
    s32 layer = arg0;

    fn_8013CC50(layer, pos, 0x473, arg2, arg3 + 1, NULL, NULL, 1, lbl_8053EF60);
    fn_8013CC50(layer, pos, 0x474, arg2, arg3 + 1, NULL, NULL, 1, lbl_8053EF60);
}
