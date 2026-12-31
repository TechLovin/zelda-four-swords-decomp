// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 index;
} AnimPlayer;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x80];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x1B0];
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x8];
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x14];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x27C */ u8 unk_0x27C[0x34];
    /* 0x2B0 */ Vec3f mTargetPos;
} UnkActor;

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

extern const f32 lbl_8053FE74;
extern const f32 lbl_8053FE80;

BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);
void fn_801F3668(UnkActor* self);

void fn_802212AC(UnkActor* self) {
    if (self->mTimer == 45) {
        self->unk_0x258 = lbl_8053FE74;
        fn_801D22A0(&self->mAnim, self->mDirection + 4, 2);
    } else if (self->mTimer > 45) {
        if (fabsf(self->mTargetPos.x - self->mPos.x) < lbl_8053FE80 &&
            fabsf(self->mTargetPos.y - self->mPos.y) < lbl_8053FE80) {
            fn_801F3668(self);
        }
    }
}
