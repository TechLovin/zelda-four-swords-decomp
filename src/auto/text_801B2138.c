/* Functions from 0x801B2138 to 0x801B22F4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_801B2138 {
    /* 0x000 */ u8 unk_0x000[0x98];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x234 - 0x9C];
    /* 0x234 */ s32 mAnimTimer;
    /* 0x238 */ u8 unk_0x238[0x240 - 0x238];
    /* 0x240 */ s32 mAnimStep;
    /* 0x244 */ u8 unk_0x244[0x24C - 0x244];
    /* 0x24C */ s32 mAnimFrame;
    /* 0x250 */ s32 mAnim;
    /* 0x254 */ s32 mPrevAnim;
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259;
} UnkActor_801B2138;

extern s32 lbl_804A35A0[3];

void fn_801B2138(UnkActor_801B2138* self, s32 anim) {
    s32 baseFrame;

    if (self->mPrevAnim != anim) {
        self->mPrevAnim = anim;
        self->unk_0x259 = 0;
        self->mAnimTimer = 0;
        self->mAnimStep = 0;
    }

    if (self->mAnimTimer != 0) {
        return;
    }

    switch (self->mAnim) {
        case 0:
            baseFrame = self->mDirection * 8;
            self->mAnimFrame = baseFrame;
            break;
        case 1:
            baseFrame = self->mDirection * 8;
            self->mAnimFrame = baseFrame + self->mAnimStep;
            self->mAnimTimer = 5;
            self->mAnimStep++;
            self->mAnimStep &= 7;
            break;
        case 2:
            self->mAnimFrame = 2;
            break;
        case 3:
            self->mAnimFrame = lbl_804A35A0[self->mAnimStep];
            self->mAnimTimer = 8;
            if (self->mAnimStep == 0) {
                self->mAnimTimer = 40;
            }
            self->mAnimStep++;
            if (self->mAnimStep > 2) {
                self->mAnimStep = 0;
                self->mAnim = 4;
                self->mPrevAnim = self->mAnim;
            }
            break;
        case 4:
            switch (self->mDirection) {
                case 0:
                    self->mDirection = 2;
                    break;
                case 1:
                    self->mDirection = 3;
                    break;
                case 2:
                    self->mDirection = 1;
                    break;
                case 3:
                    self->mDirection = 0;
                    break;
            }
            self->mAnimStep++;
            self->mAnimTimer = 5;
            if (self->mAnimStep >= 2) {
                self->mAnimStep = 0;
                self->unk_0x259 = 1;
                self->mAnim = 0;
                self->mPrevAnim = self->mAnim;
            }
            baseFrame = self->mDirection * 8;
            self->mAnimFrame = baseFrame;
            break;
    }
}
