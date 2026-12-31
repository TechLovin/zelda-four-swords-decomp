// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 index;
    /* 0x0C */ u8 unk_0xC[0x24];
    /* 0x30 */ f32 speed;
} AnimPlayer;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x248];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x24];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor;

extern const f32 lbl_8053EB24; // 1.0f
extern const f32 lbl_8053EB50; // 2.0f

void fn_801CE4BC(UnkActor* self);
BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);

static inline u8 isState1To3Or5(UnkActor* self) {
    u8 result = FALSE;

    switch (self->mState) {
        case 1:
        case 2:
        case 3:
        case 5:
            result = TRUE;
            break;
    }
    return result;
}

void fn_801B8C08(UnkActor* self) {
    s32 index = 0;
    f32 speed;

    if (isState1To3Or5(self)) {
        index = 1;
    }
    fn_801D22A0(&self->mAnim, index, 2);

    speed = lbl_8053EB24;
    if (self->mState == 3) {
        speed = lbl_8053EB50;
    }
    self->mAnim.speed = speed;
    fn_801CE4BC(self);
}
