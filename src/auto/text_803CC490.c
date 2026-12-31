// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x0[0x24C];
    /* 0x24C */ u8 unk_0x24C;
} UnkStruct_80529DEC;

typedef struct UnkStruct_803CC490 {
    /* 0x000 */ u8 unk_0x000[0x80];
    /* 0x080 */ s32 unk_0x080;
    /* 0x084 */ u8 unk_0x084[0xB0 - 0x84];
    /* 0x0B0 */ s32 mTimer;
    /* 0x0B4 */ u8 unk_0x0B4[0x110 - 0xB4];
    /* 0x110 */ u8 mState;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 mPrevState;
    /* 0x113 */ u8 unk_0x113;
} UnkStruct_803CC490;

extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_8051C1A0[]; // the memory card manager

s32 fn_803B9BDC(void* self);
void fn_803CE4CC(UnkStruct_803CC490* self);
