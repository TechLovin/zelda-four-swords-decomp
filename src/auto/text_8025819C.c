// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect;

typedef struct UnkTarget_8025819C {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ f32 mPosX;
    /* 0x10 */ f32 mPosY;
    /* 0x14 */ u8 unk_0x14[0x4C];
    /* 0x60 */ UnkRect mRect;
} UnkTarget_8025819C;

typedef struct UnkActor_8025819C {
    /* 0x000 */ u8 unk_0x0[0x5A0];
    /* 0x5A0 */ UnkRect mTargetRect;
    /* 0x5B0 */ u8 unk_0x5B0[0x58C];
    /* 0xB3C */ s32 mTargetId;
    /* 0xB40 */ u8 unk_0xB40[0x30];
    /* 0xB70 */ s32 unk_0xB70;
} UnkActor_8025819C;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

#pragma exceptions on
void fn_8025819C(UnkActor_8025819C* self) {
    s32 targetId = self->mTargetId;

    if (targetId >= 0) {
        UnkTarget_8025819C* target = fn_801F666C(fn_801F856C(), targetId);

        if (target == NULL) {
            self->mTargetId = -1;
            self->unk_0xB70 = -1;
        } else {
            f32 x = target->mPosX;
            f32 y = target->mPosY;

            self->unk_0xB70 = target->unk_0x4;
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
}
#pragma exceptions reset
