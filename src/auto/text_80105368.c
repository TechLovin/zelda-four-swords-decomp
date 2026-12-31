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

/* See fn_801D267C (the constructor) for the fields. */
typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer; /* size = 0x38 */

typedef struct UnkStruct_80105368 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x374 - 0x4];
    /* 0x374 */ AnimPlayer mAnimPlayer;
} UnkStruct_80105368;

extern u8 lbl_8049CBE0[]; /* vtable */
extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);

UnkStruct_80105368* fn_80105368(UnkStruct_80105368* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049CBE0;
        if (&self->mAnimPlayer != NULL && &self->mAnimPlayer.mFrameCtrl != NULL) {
            self->mAnimPlayer.mFrameCtrl.vtable = lbl_8049CC34;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
