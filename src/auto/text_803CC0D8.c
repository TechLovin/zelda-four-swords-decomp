// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x0[0x24C];
    /* 0x24C */ u8 unk_0x24C;
} UnkStruct_80529DEC;

typedef struct UnkStruct_803CC0D8 {
    /* 0x000 */ u8 unk_0x000[0x80];
    /* 0x080 */ s32 unk_0x080;
    /* 0x084 */ u8 unk_0x084[0xB0 - 0x84];
    /* 0x0B0 */ s32 mTimer;
    /* 0x0B4 */ u8 unk_0x0B4[0x110 - 0xB4];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
    /* 0x113 */ u8 unk_0x113;
} UnkStruct_803CC0D8;

extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_8051C1A0[]; // the memory card manager

s32 fn_803B9C5C(void* self);

void fn_803CC0D8(UnkStruct_803CC0D8* self) {
    s32 result = fn_803B9C5C(lbl_8051C1A0);

    if (result == 1) {
        self->unk_0x080 = 0x55;
        self->mPrevState = self->mState;
        self->mState = 0xE;
        self->unk_0x113 = 0;
        lbl_80529DEC.unk_0x24C = 0;
        self->mTimer = 90;
    } else if (result == 2) {
        self->unk_0x080 = 0x56;
        self->mPrevState = self->mState;
        self->mState = 0;
        self->unk_0x113 = 0;
        lbl_80529DEC.unk_0x24C = 0;
    }
}
