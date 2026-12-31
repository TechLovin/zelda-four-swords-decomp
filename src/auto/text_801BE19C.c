// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x114];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x248 - 0x118];
    /* 0x248 */ s32 mState;
} UnkActor;

u8 fn_801CEBD0(UnkActor* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
void fn_801F3128(UnkActor* actor, Vec2f* center);
u8 fn_80238548(s32 index, s32 arg1, Vec2f* pos, s32 arg3);
s32 fn_8023B6CC(s32 player);
u8 fn_8023E854(s32 index);

u8 fn_801BE19C(UnkActor* self) {
    u8 result = FALSE;
    s32 i;

    if (self->mState == 2) {
        for (i = 0; i < 4; i++) {
            if (i == fn_801F285C(self, NULL, NULL, 1, i)) {
                fn_8023B6CC(i);
                if (!fn_8023E854(i)) {
                    Vec2f center;

                    fn_801F3128(self, &center);
                    if (fn_80238548(i, self->unk_0x114, &center, 10)) {
                        result = TRUE;
                    }
                }
            }
        }
        if (result) {
            fn_801F0E34(self, 0x4000C, 0);
        }
    } else {
        result = fn_801CEBD0(self);
    }
    return result;
}
