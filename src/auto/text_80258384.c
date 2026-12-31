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

typedef struct UnkTarget_80258384 {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x4];
    /* 0x0C */ f32 mPosX;
    /* 0x10 */ f32 mPosY;
    /* 0x14 */ u8 unk_0x14[0x4C];
    /* 0x60 */ UnkRect mRect;
} UnkTarget_80258384;

typedef struct UnkActor_80258384 {
    /* 0x000 */ u8 unk_0x0[0x550];
    /* 0x550 */ UnkRect mTargetRects[3];
    /* 0x580 */ u8 unk_0x580[0x59C];
    /* 0xB1C */ s32 mTargetIds[3];
    /* 0xB28 */ u8 unk_0xB28[0x34];
    /* 0xB5C */ s32 unk_0xB5C[3];
} UnkActor_80258384;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

void fn_80258384(UnkActor_80258384* self) {
    s32 targetId;
    s32 i;

    for (i = 0; i < 3; i++) {
        targetId = self->mTargetIds[i];

        if (targetId >= 0) {
            UnkTarget_80258384* target = fn_801F666C(fn_801F856C(), targetId);

            if (target == NULL) {
                self->mTargetIds[i] = -1;
                self->unk_0xB5C[i] = -1;
            } else {
                f32 x = target->mPosX;
                f32 y = target->mPosY;

                self->unk_0xB5C[i] = target->unk_0x4;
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
}
