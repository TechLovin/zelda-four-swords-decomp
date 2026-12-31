// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkFrameCtrl {
    /* 0x00 */ f32 mStart;
    /* 0x04 */ u8 mMode;
    /* 0x05 */ u8 mState;
    /* 0x06 */ u8 unk_0x06[6];
    /* 0x0C */ f32 mRate;
    /* 0x10 */ f32 mFrame;
} UnkFrameCtrl;

typedef struct UnkAnim {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ s32 mFrameMax;
    /* 0x10 */ u8 unk_0x10[0x14];
    /* 0x24 */ UnkFrameCtrl mFrameCtrl;
} UnkAnim;

extern const f32 lbl_8053F040;
extern const f32 lbl_8053F044;
extern const f32 lbl_8053F048;

BOOL fn_800C3638(void* frameCtrl, f32 frame);

static inline u8 isPlayOnce(UnkAnim* self) {
    return self->mFrameCtrl.mMode == 0;
}

static inline BOOL isStopped(UnkAnim* self) {
    BOOL result = FALSE;

    if ((self->mFrameCtrl.mState & 1) ||
        (self->mFrameCtrl.mMode == 0 && lbl_8053F040 == self->mFrameCtrl.mRate &&
         self->mFrameCtrl.mFrame > (f32)self->mFrameMax - lbl_8053F048)) {
        result = TRUE;
    }
    return result;
}

static inline BOOL isLoopEnd(UnkAnim* self) {
    BOOL result = FALSE;

    if (self->mFrameCtrl.mMode == 2 &&
        fn_800C3638(&self->mFrameCtrl, (f32)self->mFrameMax - lbl_8053F044)) {
        result = TRUE;
    }
    return result;
}

BOOL fn_801D208C(UnkAnim* self) {
    BOOL result = FALSE;
    u8 playOnce = isPlayOnce(self);

    if (playOnce) {
        result = FALSE;
        if ((self->mFrameCtrl.mState & 1) ||
            (self->mFrameCtrl.mMode == 0 && lbl_8053F040 == self->mFrameCtrl.mRate &&
             self->mFrameCtrl.mFrame > (f32)self->mFrameMax - lbl_8053F048)) {
            result = TRUE;
        }
    } else if (self->mFrameCtrl.mMode == 2) {
        result = isLoopEnd(self);
    }
    return result;
}
