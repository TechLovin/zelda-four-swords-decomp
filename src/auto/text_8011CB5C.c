// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkAnim {
    /* 0x00 */ s32 mAnim;
    /* 0x04 */ s32 mPrevAnim;
    /* 0x08 */ s32 mFrame;
    /* 0x0C */ s8 mDirection;
    /* 0x0D */ u8 mIndex;
    /* 0x10 */ s32 mTimer;
    /* 0x14 */ u32 mFlags;
} UnkAnim;

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x090; /* packed parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x234 - 0x9C];
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 mState;
    /* 0x23C */ u8 unk_0x23C[0x278 - 0x23C];
    /* 0x278 */ UnkAnim mAnim;
} Actor;

extern const f32 lbl_8053C858;

void fn_800FEB78(UnkAnim* self, s32 anim);
void fn_8010DF98(Actor* self);
void fn_8011B878(Actor* self, u32 state);

void fn_8011CB5C(Actor* self) {
    fn_8010DF98(self);
    self->mType = self->unk_0x090 & 0xF;
    self->mDirection = (s8)((self->unk_0x090 >> 4) & 3);
    switch (self->mType) {
        case 1:
            fn_8011B878(self, 13);
            self->mDirection = 3;
            fn_800FEB78(&self->mAnim, 0);
            break;
        case 2:
            fn_8011B878(self, 22);
            self->mDirection = 3;
            fn_800FEB78(&self->mAnim, 1);
            self->mPos.y += lbl_8053C858;
            break;
        default:
            fn_800FEB78(&self->mAnim, 0);
            break;
    }
    self->mAnim.mDirection = self->mDirection;
}
