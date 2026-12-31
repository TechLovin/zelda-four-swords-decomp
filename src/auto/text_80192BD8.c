// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80192BD8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimers[10];
} UnkActor_80192BD8;

extern const f32 lbl_8053E298;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_801F2B7C(UnkActor_80192BD8* self, s32 arg1, s32 arg2, s32 arg3);

void fn_80192BD8(UnkActor_80192BD8* self) {
    s32 i;

    switch (self->mState) {
        case 44:
            self->mTimers[0] = 50;
            fn_8013CC50(self->mLayer, &self->mPos, 0x359, 0, 0, NULL, NULL, 1, lbl_8053E298);
            fn_8013CC50(self->mLayer, &self->mPos, 0x35A, 0, 0, NULL, NULL, 1, lbl_8053E298);
            fn_8013CC50(self->mLayer, &self->mPos, 0x35B, 0, 0, NULL, NULL, 1, lbl_8053E298);
            self->mState = 45;
            /* fallthrough */
        case 45:
            if (self->mTimers[0] == 0) {
                self->unk_0x11C = 0;
            }
            break;
    }

    fn_801F2B7C(self, -100, -1, 1);

    for (i = 0; i < 10; i++) {
        if (self->mTimers[i] > 0) {
            self->mTimers[i]--;
        }
    }
}
