// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_80104EB0 {
    /* 0x000 */ u8 pad_0x000[0x90];
    /* 0x090 */ u32 unk_0x090; /* flags */
    /* 0x094 */ u8 pad_0x094[0x1B4];
    /* 0x248 */ u16 mTimer;
    /* 0x24A */ u16 mFrame;
    /* 0x24C */ u8 pad_0x24C[0x3];
    /* 0x24F */ u8 mState;
} UnkStruct_80104EB0;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_80230534(u8 arg0);
u8 fn_8023077C(void);
void fn_80230FD0(s32 index, s32 arg1);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);
u8 fn_8030C210(void* self, Vec3f* pos);

s32 fn_80104EB0(UnkStruct_80104EB0* self) {
    s32 i;

    if (!(self->unk_0x090 & 0x40)) {
        return TRUE;
    }
    switch (self->mState) {
    case 0:
        if (fn_8023077C()) {
            self->mState++;
            self->mTimer = 30;
        }
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i)) {
                fn_8030C210(lbl_8053AB10->unk_0x24, fn_8023E724(i));
            }
        }
        self->mTimer--;
        if (self->mTimer == 0) {
            self->mFrame++;
            for (i = 0; i < 4; i++) {
                if (fn_8023F264(i)) {
                    fn_80230498(i, fn_8023E724(i), self->mFrame + 0xDB, 0xFF, -0x80, -0x80, 1);
                    if (self->mFrame == 1) {
                        fn_80230FD0(i, 0x10001);
                    }
                }
            }
            self->mTimer = 2;
            if (self->mFrame == 13) {
                self->mState++;
                self->mTimer = 50;
            }
        }
        break;
    case 2:
        self->mTimer--;
        if (self->mTimer == 0) {
            self->mState = 0;
            self->mFrame = 0;
            fn_80230534(0);
            return TRUE;
        }
        break;
    }
    return FALSE;
}
