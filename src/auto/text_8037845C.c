// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

#pragma cplusplus on
class UnkActor_8037845C {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);

    /* 0x004 */ u8 pad_0x004[0x240];
    /* 0x244 */ s32 mTimer;
    /* 0x248 */ s32 mState; /* negative once finished */
    /* 0x24C */ s32 mFrame;
};

extern "C" {
extern const s32 lbl_804751A8[]; /* how long each frame is shown */

void fn_801F0D20(UnkActor_8037845C* self, u32 soundId);
void fn_801F3668(UnkActor_8037845C* self);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_80230534(s32 index);
u8 fn_8023077C(void);
void fn_80230FD0(s32 index, s32 arg1);
Vec3f* fn_8023E724(s32 player); /* the player's position */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_8037845C(UnkActor_8037845C* self) {
    s32 i;

    if (self->mTimer > 0) {
        self->mTimer--;
    }
    if (self->mState < 0) {
        return FALSE;
    }
    if (self->mState < 4) {
        if (fn_8023077C()) {
            self->mState = 4;
            self->mTimer = 50;
            self->mFrame = 0;
            for (i = 0; i < 4; i++) {
                fn_80230498(i, fn_8023E724(i), 0xE8, 0xFF, -0x80, -0x80, 1);
            }
        }
        return TRUE;
    }
    if (self->mFrame == 0 && self->mTimer > 30) {
        for (i = 0; i < 4; i++) {
            fn_80230498(i, fn_8023E724(i), 0xE8, 0xFF, -0x80, -0x80, 1);
        }
        return TRUE;
    }
    if (self->mFrame < 13) {
        if (self->mTimer == 0) {
            self->mFrame++;
            self->mTimer = lbl_804751A8[self->mFrame];
            for (i = 0; i < 4; i++) {
                fn_80230498(i, fn_8023E724(i), self->mFrame + 0xDB, 0xFF, -0x80, -0x80, 1);
                if (self->mFrame == 1) {
                    fn_80230FD0(i, 0x10001);
                }
            }
            if (self->mFrame == 13) {
                self->mTimer = 25;
            }
        }
    } else if (self->mTimer == 0 && fn_80230534(0)) {
        self->mState = -1;
        fn_801F0D20(self, 3);
        self->unkVirtual_0x30(0xFF, 1);
        fn_801F3668(self);
    }
    return TRUE;
}
#pragma cplusplus reset
