// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim {
    /* 0x00 */ s32 mAnim;
    /* 0x04 */ s32 mPrevAnim;
    /* 0x08 */ s32 mFrame;
    /* 0x0C */ s8 mDirection;
    /* 0x0D */ u8 mIndex;
    /* 0x10 */ s32 mTimer;
    /* 0x14 */ u32 mFlags;
} UnkAnim;

void fn_800FE8C0(UnkAnim* self);

void fn_800FEB78(UnkAnim* self, s32 anim) {
    self->mAnim = anim;
    self->mPrevAnim = 10;
    self->mDirection = 0;
    fn_800FE8C0(self);
}
