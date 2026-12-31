// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 unk_0x10;
} AnimPlayer;

typedef struct UnkStruct_801E6A84 {
    /* 0x00 */ s32 mState;
    /* 0x04 */ s32 mTimer;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ u8 unk_0xC[4]; /* per player */
    /* 0x10 */ AnimPlayer mAnim;
} UnkStruct_801E6A84;

void fn_801D1C18(AnimPlayer* anim);
u8 fn_801D21F0(AnimPlayer* anim);
void fn_801E67C4(UnkStruct_801E6A84* self, s32 state);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
Vec3f* fn_8023E724(s32 player); /* the player's position */

BOOL fn_801E667C(UnkStruct_801E6A84* self) {
    s32 i;
    s32 frame;
    BOOL result = FALSE;

    self->mTimer++;
    if (self->mTimer < 0) {
        self->mTimer = 0;
    }

    switch (self->mState) {
        case 0:
            break;
        case 1:
            if (self->mTimer >= 400) {
                fn_801E67C4(self, 2);
            }
            break;
        case 2:
            fn_801D1C18(&self->mAnim);
            frame = self->mAnim.unk_0x10;
            for (i = 0; i < 4; i++) {
                if (self->unk_0xC[i]) {
                    fn_80230498(i, fn_8023E724(i), frame, 0xFF, -0x80, -0x80, 1);
                }
            }
            if (fn_801D21F0(&self->mAnim)) {
                fn_801E67C4(self, 3);
            }
            break;
        case 3:
            if (self->mTimer >= 130) {
                fn_801E67C4(self, 4);
            }
            break;
        case 4:
            result = TRUE;
            break;
    }
    return result;
}
