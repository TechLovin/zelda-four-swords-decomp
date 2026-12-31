// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct Actor {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ Vec3f mPos;
} Actor;

extern const f32 lbl_8053EE08;

s32 fn_801D05F8(Actor* actor, Vec3f* pos, f32 range);
u8 fn_801D0D50(Actor* actor, s32 index, Vec3f* pos, f32 speed);

BOOL fn_801C5348(Actor* actor, f32 speed) {
    BOOL result = FALSE;
    s32 index = fn_801D05F8(actor, &actor->mPos, lbl_8053EE08);

    if (index >= 0 && fn_801D0D50(actor, index, &actor->mPos, speed)) {
        result = TRUE;
    }
    return result;
}
