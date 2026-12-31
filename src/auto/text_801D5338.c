// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim {
    /* 0x00 */ s16** unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20;
} UnkAnim;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x248];
    /* 0x248 */ s32 unk_0x248; // state
    /* 0x24C */ u8 unk_0x24C[0x270 - 0x24C];
    /* 0x270 */ UnkAnim mAnim;
} UnkActor;

void fn_801D1C18(UnkAnim* anim);

/* updates the animation, except in the states that hold it */
void fn_801D5338(UnkActor* self) {
    switch (self->unk_0x248) {
        case 6:
        case 7:
        case 11:
        case 23:
        case 24:
        case 25:
        case 26:
            break;
        default:
            fn_801D1C18(&self->mAnim);
            break;
    }
}
