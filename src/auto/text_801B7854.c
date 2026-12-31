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
    /* 0x0C */ u8 unk_0x0C[0x18];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x98];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x9C[0x1B8];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x18];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor;

extern const f32 lbl_8053EAF0;
extern const f32 lbl_8053EAF4;
extern const f32 lbl_8053EAF8;
extern const f32 lbl_8053EAFC;
extern const f32 lbl_8053EB00;

s32 fn_801D2264(AnimPlayer* anim, s32 index, s32 mode);
void fn_801CE4BC(UnkActor* self);

static inline f32 lerp(f32 start, f32 end, f32 ratio) {
    return ratio * (end - start) + start;
}

void fn_801B7854(UnkActor* self) {
    f32 ratio;

    fn_801D2264(&self->mAnim, self->unk_0x98, 2);
    ratio = self->unk_0x254 - 0.4f;
    ratio *= 1.0f / 1.1f;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    ratio *= 2.0f;
    self->mAnim.mFrameCtrl.mRate = ratio + 1.0f;
    fn_801CE4BC(self);
}
