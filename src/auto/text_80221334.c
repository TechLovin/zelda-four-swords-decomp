// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkEffect UnkEffect;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 index;
} AnimPlayer;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x24C - 0x9C];
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x270 - 0x250];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor;

extern const f32 lbl_8053FE74;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_801CD30C(s32 direction); // next direction when turning
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_8022149C(UnkActor* self, s32 state);

void fn_80221334(UnkActor* self) {
    if (self->mTimer >= 115) {
        fn_8022149C(self, 2);
    } else {
        if (self->mTimer == 70) {
            fn_8013CC50(self->mLayer, &self->mPos, 0x416, 0, 0, NULL, NULL, 1, lbl_8053FE74);
            fn_8013CC50(self->mLayer, &self->mPos, 0x417, 0, 0, NULL, NULL, 1, lbl_8053FE74);
        }
        if (self->mTimer % 4 == 0) {
            self->mDirection = fn_801CD30C(self->mDirection);
            fn_801D22DC(&self->mAnim, self->mDirection, 0, 0);
        }
    }
}
