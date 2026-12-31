// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkTarget_80258470 {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ f32 mPosX;
    /* 0x10 */ f32 mPosY;
    /* 0x14 */ u8 unk_0x14[0x4C];
    /* 0x60 */ UnkRect mRect;
} UnkTarget_80258470;

typedef struct UnkActor_80258470 {
    /* 0x000 */ u8 unk_0x0[0x540];
    /* 0x540 */ UnkRect mTargetRect;
    /* 0x550 */ u8 unk_0x550[0x5C8];
    /* 0xB18 */ s32 mTargetId;
    /* 0xB1C */ u8 unk_0xB1C[0x3C];
    /* 0xB58 */ s32 unk_0xB58;
} UnkActor_80258470;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

#pragma exceptions on
void fn_80258470(UnkActor_80258470* self) {
    UnkTarget_80258470* target = fn_801F666C(fn_801F856C(), self->mTargetId);

    if (target == NULL) {
        self->mTargetId = -1;
        self->unk_0xB58 = -1;
    } else {
        f32 x = target->mPosX;
        f32 y = target->mPosY;

        self->unk_0xB58 = target->unk_0x4;
        self->mTargetRect.left = target->mRect.left;
        self->mTargetRect.top = target->mRect.top;
        self->mTargetRect.right = target->mRect.right;
        self->mTargetRect.bottom = target->mRect.bottom;
        self->mTargetRect.left += x;
        self->mTargetRect.top += y;
        self->mTargetRect.right += x;
        self->mTargetRect.bottom += y;
    }
}
#pragma exceptions reset
