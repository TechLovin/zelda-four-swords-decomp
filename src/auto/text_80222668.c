// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 unk_0x8; /* current animation */
    /* 0x0C */ u8 unk_0xC[0x38 - 0xC];
} AnimPlayer; // size 0x38

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x98];
    /* 0x098 */ s32 unk_0x98; // direction (0-3)
    /* 0x09C */ u8 unk_0x9C[0x248 - 0x9C];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x270 - 0x254];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2BC - 0x2A8];
    /* 0x2BC */ s32 unk_0x2BC;
} UnkActor;

void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_80222730(UnkActor* self);

void fn_80222668(UnkActor* self, s32 state) {
    switch (state) {
        case 3:
            self->unk_0x250 = 120;
            fn_801D22DC(&self->mAnim, self->unk_0x98, 0, 0);
            break;
        case 5:
            fn_801D22DC(&self->mAnim, 27, 0, 0);
            break;
        case 6:
            fn_80222730(self);
            self->unk_0x2BC++;
            break;
        case 7:
            fn_801D22DC(&self->mAnim, self->unk_0x98, 0, 0);
            break;
    }
    self->mTimer = 0;
    self->mState = state;
}
