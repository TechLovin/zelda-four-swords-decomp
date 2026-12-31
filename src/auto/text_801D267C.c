// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mAttribute;
    /* 0x05 */ u8 mState;
    /* 0x06 */ s16 mStart;
    /* 0x08 */ s16 mEnd;
    /* 0x0A */ s16 mLoop;
    /* 0x0C */ f32 mRate;
    /* 0x10 */ f32 mFrame;
} J3DFrameCtrl; /* size = 0x14 */

/* See fn_801D2608 for the animation lists. */
typedef struct AnimPlayer {
    /* 0x00 */ const void** anims;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 index;
    /* 0x0C */ s32 unk_0x0C; /* frame count */
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 minFrame; /* lowest frame used by any of the animations */
    /* 0x18 */ s32 maxFrame; /* highest one */
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20;
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer; /* size = 0x38 */

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */

void fn_800C3608(J3DFrameCtrl* self, s16 endFrame); /* J3DFrameCtrl::init */

/* AnimPlayer constructor */
AnimPlayer* fn_801D267C(AnimPlayer* self) {
    self->anims = NULL;
    self->count = 0;
    self->index = -1;
    self->unk_0x0C = 0;
    self->unk_0x10 = 0;
    self->minFrame = 0x7FFFFFFF;
    self->maxFrame = 0x80000000;
    self->unk_0x1C = 0;
    self->unk_0x20 = 0;
    self->mFrameCtrl.vtable = lbl_8049CC34;
    fn_800C3608(&self->mFrameCtrl, 0);
    return self;
}
