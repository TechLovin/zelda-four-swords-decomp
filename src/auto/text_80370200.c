// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x264];
    /* 0x264 */ Vec3f mPlayerPos[4];
    /* 0x294 */ Vec3f mTargetPos[4];
    /* 0x2C4 */ u8 unk_0x2C4[0x340 - 0x2C4];
    /* 0x340 */ s32 mTargetDirection[4];
    /* 0x350 */ u8 unk_0x350[0x39C - 0x350];
    /* 0x39C */ s32 mPlayer;
} UnkActor;

typedef struct TargetFlags {
    /* 0x0 */ u8 mFlags[4];
} TargetFlags; // size 0x4

extern const TargetFlags lbl_80543F68; // all FALSE
extern f32 lbl_80534C00[];          // atan table
extern const s32 lbl_80474F4C[4];   // opposite of each direction: 1, 0, 3, 2
extern const f32 lbl_80542DE0;      // 100000.0f
extern const f32 lbl_80542DE4;      // 32768.0f / 3.1415927f

f32 fn_80047204(const Vec3f* a, const Vec3f* b);         // distance
f32 fn_80093340(const f32* table, f32 y, f32 x);         // atan2, in radians
s32 fn_80230CFC(s32 player);                             // direction of a player

static inline u16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_80542DE4;
}

s32 fn_80370200(UnkActor* self) {
    s32 i;
    s32 player = self->mPlayer;
    TargetFlags facing = lbl_80543F68;
    f32 minDistance = lbl_80542DE0;
    s32 nearest = -1;
    u8 found = FALSE;

    for (i = 0; i < 4; i++) {
        u32 angle = atan2Angle(self->mPlayerPos[player].y - self->mTargetPos[i].y,
                               self->mPlayerPos[player].x - self->mTargetPos[i].x);

        if (angle >= 0x2000 && angle < 0x6000) {
            if (self->mTargetDirection[i] != 2) {
                continue;
            }
        } else if (angle >= 0x6000 && angle < 0xA000) {
            if (self->mTargetDirection[i] != 1) {
                continue;
            }
        } else if (angle >= 0xA000 && angle < 0xE000) {
            if (self->mTargetDirection[i] != 3) {
                continue;
            }
        } else if (self->mTargetDirection[i] != 0) {
            continue;
        }

        if (fn_80230CFC(player) == lbl_80474F4C[self->mTargetDirection[i]]) {
            facing.mFlags[i] = TRUE;
            found = TRUE;
        }
    }

    if (!found) {
        return -1;
    }

    for (i = 0; i < 4; i++) {
        if (facing.mFlags[i] == TRUE) {
            f32 distance = fn_80047204(&self->mPlayerPos[player], &self->mTargetPos[i]);

            if (distance < minDistance) {
                minDistance = distance;
                nearest = i;
            }
        }
    }
    return nearest;
}
