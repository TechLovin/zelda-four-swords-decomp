// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x244 - 0x18];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x260 - 0x248];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x268 - 0x264];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x270 - 0x26C];
    /* 0x270 */ s32 unk_0x270; /* a player is in range */
    /* 0x274 */ s32 mPlayer;   /* that player, or its leader; -1 if none */
    /* 0x278 */ u8 unk_0x278[0x27C - 0x278];
    /* 0x27C */ s32 unk_0x27C;
} UnkActor;

extern const f32 lbl_805425D8; /* 0.0f */
extern const f32 lbl_80542618;
extern const f32 lbl_8054261C;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_8022CAF8(s32 player);
s32 fn_8022F3DC(s32 player); /* leader of a player, -1 if none */
u8 fn_8022F514(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline f32 square(f32 x) {
    return x * x;
}

s32 fn_80350530(UnkActor* self) {
    s32 wasInRange = self->unk_0x270;
    s32 i;

    self->unk_0x270 = 0;
    for (i = 0; i < 4; i++) {
        if (fn_8022F514(i) != 1 || fn_8022CAF8(i) != 5) {
            f32 x = self->mPos.x;
            f32 y = self->mPos.y;
            f32 rangeSq = lbl_80542618;
            Vec3f* pos;
            f32 dx;
            f32 dy;

            if (wasInRange) {
                rangeSq = square(lbl_8054261C + self->unk_0x260);
            }
            pos = fn_8023E724(i);
            dx = x - pos->x;
            dy = y - pos->y;
            if (square(dx) + square(dy) < rangeSq && lbl_805425D8 == fn_8023E724(i)->z) {
                if (!wasInRange) {
                    fn_801F0E34(self, 0x30009, 0);
                    self->unk_0x27C = 0;
                    self->mPlayer = i;
                    if (fn_8022F514(i) == 1) {
                        self->mPlayer = fn_8022F3DC(i);
                    }
                }
                self->unk_0x270 = 1;
                if (self->unk_0x244 <= 0) {
                    return self->unk_0x268;
                }
                return -1;
            }
        }
    }
    self->unk_0x27C = 0;
    self->mPlayer = -1;
    self->unk_0x244 = 0;
    return -1;
}
