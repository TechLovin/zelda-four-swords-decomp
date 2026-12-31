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

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 index;
    /* 0x0C */ s32 unk_0x0C; /* frame count */
    /* 0x10 */ u8 unk_0x10[0x14];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer;

static inline BOOL J3DFrameCtrl_checkState(const J3DFrameCtrl* self, u8 state) {
    return self->mState & state;
}

static inline u8 J3DFrameCtrl_getAttribute(const J3DFrameCtrl* self) {
    return self->mAttribute;
}

static inline f32 J3DFrameCtrl_getRate(const J3DFrameCtrl* self) {
    return self->mRate;
}

static inline f32 J3DFrameCtrl_getFrame(const J3DFrameCtrl* self) {
    return self->mFrame;
}

extern const f32 lbl_8053F040;
extern const f32 lbl_8053F048;

BOOL fn_801D21F0(AnimPlayer* anim) {
    BOOL result = FALSE;

    if ((anim->mFrameCtrl.mState & 1) ||
        (anim->mFrameCtrl.mAttribute == 0 && lbl_8053F040 == anim->mFrameCtrl.mRate &&
         anim->mFrameCtrl.mFrame > (f32)anim->unk_0x0C - lbl_8053F048)) {
        result = TRUE;
    }
    return result;
}
