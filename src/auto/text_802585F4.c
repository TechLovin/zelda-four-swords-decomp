// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkTarget_802585F4 {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ f32 mPosX;
    /* 0x10 */ f32 mPosY;
    /* 0x14 */ u8 unk_0x14[0x4C];
    /* 0x60 */ UnkRect mRect;
} UnkTarget_802585F4;

typedef struct UnkActor_802585F4 {
    /* 0x000 */ u8 unk_0x0[0x4E0];
    /* 0x4E0 */ UnkRect mTargetRects[3];
    /* 0x510 */ u8 unk_0x510[0x5F0];
    /* 0xB00 */ s32 mTargetIds[3];
    /* 0xB0C */ u8 unk_0xB0C[0x34];
    /* 0xB40 */ s32 unk_0xB40[3];
} UnkActor_802585F4;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

void fn_802585F4(UnkActor_802585F4* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        UnkTarget_802585F4* target = fn_801F666C(fn_801F856C(), self->mTargetIds[i]);

        if (target == NULL) {
            self->mTargetIds[i] = -1;
            self->unk_0xB40[i] = -1;
        } else {
            f32 x = target->mPosX;
            f32 y = target->mPosY;

            self->unk_0xB40[i] = target->unk_0x4;
            self->mTargetRects[i].left = target->mRect.left;
            self->mTargetRects[i].top = target->mRect.top;
            self->mTargetRects[i].right = target->mRect.right;
            self->mTargetRects[i].bottom = target->mRect.bottom;
            self->mTargetRects[i].left += x;
            self->mTargetRects[i].top += y;
            self->mTargetRects[i].right += x;
            self->mTargetRects[i].bottom += y;
        }
    }
}
