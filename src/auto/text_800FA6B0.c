// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

extern "C" void fn_800FA6B0(struct UnkActor* self);
extern "C" void fn_801F0E34(struct UnkActor* actor, u32 soundId, s32 arg2);

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x278];
    /* 0x278 */ u8 mAnimFrame;
    /* 0x279 */ u8 mAnimIndex;
    /* 0x27A */ u8 mAnimTimer;
    /* 0x27C */ s32 mAnim;
    /* 0x280 */ s32 mPrevAnim;
} UnkActor;

/* frames of each animation (0xFF ends it) and how long each one is shown */
extern u8 lbl_8049C61C[12];
extern u8 lbl_8049C628[12];
extern u8 lbl_80539E80[8];
extern u8 lbl_80539E88[8];
extern u8 lbl_80539E90[4];
extern u8 lbl_80539E94[4];
extern u8 lbl_80539E98[8];
extern u8 lbl_80539EA0[8];

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_800FA6B0(UnkActor* self) {
    s32 anim;

    if (self->mPrevAnim != (anim = self->mAnim)) {
        self->mPrevAnim = anim;
        self->mAnimTimer = 0;
        self->mAnimIndex = 0;
    }
    switch (self->mAnim) {
        case 0:
            self->mAnimFrame = lbl_8049C61C[self->mAnimIndex];
            if (self->mAnimFrame == 0xFF) {
                self->mAnimFrame = 3;
                self->mAnimTimer = 0;
            } else if (self->mAnimTimer == lbl_8049C628[self->mAnimIndex]) {
                self->mAnimTimer = 0;
                self->mAnimIndex++;
            }
            if (self->mAnimTimer == 0 && (self->mAnimIndex == 0 || self->mAnimIndex == 6)) {
                fn_801F0E34(self, 0x40026, 0);
            }
            break;
        case 1:
            self->mAnimFrame = lbl_80539E80[self->mAnimIndex];
            if (self->mAnimFrame == 0xFF) {
                self->mAnimFrame = 0;
                self->mAnimTimer = 0;
            } else if (self->mAnimTimer == lbl_80539E88[self->mAnimIndex]) {
                self->mAnimTimer = 0;
                self->mAnimIndex++;
            }
            if (self->mAnimTimer == 0 && self->mAnimIndex == 0) {
                fn_801F0E34(self, 0x40027, 0);
            }
            break;
        case 2:
            self->mAnimFrame = lbl_80539E90[self->mAnimIndex];
            if (self->mAnimFrame == 0xFF) {
                self->mAnimFrame = 6;
                self->mAnimTimer = 0;
            } else if (self->mAnimTimer == lbl_80539E94[self->mAnimIndex]) {
                self->mAnimTimer = 0;
                self->mAnimIndex++;
            }
            break;
        case 3:
            self->mAnimFrame = 0;
            break;
        case 4:
            self->mAnimFrame = 7;
            break;
        case 5:
            self->mAnimFrame = 8;
            break;
        case 6:
            self->mAnimFrame = 9;
            break;
        case 7:
            self->mAnimFrame = 10;
            break;
        case 8:
            self->mAnimFrame = lbl_80539E98[self->mAnimIndex];
            if (self->mAnimFrame == 0xFF) {
                self->mAnimFrame = 3;
                self->mAnimTimer = 0;
            } else if (self->mAnimTimer == lbl_80539EA0[self->mAnimIndex]) {
                self->mAnimTimer = 0;
                self->mAnimIndex++;
            }
            break;
    }
    self->mAnimTimer++;
}
