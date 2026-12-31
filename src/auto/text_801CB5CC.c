// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

extern const f32 lbl_8053EF60; /* 1.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

#pragma exceptions on
void fn_801CB5CC(u32 layer, const Vec3f* pos, s32 arg2, s32 arg3) {
    fn_8013CC50(layer, pos, 0xFF, arg2, arg3 + 1, NULL, NULL, 1, lbl_8053EF60);
    fn_8013CC50(layer, pos, 0x100, arg2, arg3 + 1, NULL, NULL, 1, lbl_8053EF60);
    fn_8013CC50(layer, pos, 0x101, arg2, arg3 + 1, NULL, NULL, 1, lbl_8053EF60);
}
