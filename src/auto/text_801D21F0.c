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

extern const f32 lbl_8053F040;
extern const f32 lbl_8053F048;
