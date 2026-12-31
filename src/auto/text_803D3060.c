// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x0[0x24C];
    /* 0x24C */ u8 unk_0x24C;
} UnkStruct_80529DEC;

typedef struct UnkStruct_803D3060 {
    /* 0x0000 */ u8 unk_0x0[0x54];
    /* 0x0054 */ s32 unk_0x54;
    /* 0x0058 */ u8 unk_0x58[0x7C - 0x58];
    /* 0x007C */ s32 mTimer;
    /* 0x0080 */ u8 unk_0x80[0x1B4 - 0x80];
    /* 0x01B4 */ u8 unk_0x1B4;
    /* 0x01B5 */ u8 unk_0x1B5[0x216D - 0x1B5];
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E;
    /* 0x216F */ u8 unk_0x216F[0x2177 - 0x216F];
    /* 0x2177 */ u8 unk_0x2177;
} UnkStruct_803D3060;

extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_8051C1A0[]; // the memory card manager

s32 fn_803B9BDC(void* self);

void fn_803D3060(UnkStruct_803D3060* self) {
    s32 result = fn_803B9BDC(lbl_8051C1A0);

    if (result == 1) {
        self->unk_0x54 = 0x80;
        self->unk_0x2177 = 0;
        self->unk_0x216D = 0x14;
        self->unk_0x216E = 0;
        lbl_80529DEC.unk_0x24C = 0;
        self->unk_0x1B4 = 1;
        self->mTimer = 90;
    } else if (result == 2) {
        self->unk_0x54 = 0x7F;
        self->unk_0x2177 = 0;
        self->unk_0x216D = 0x17;
        self->unk_0x216E = 0;
        lbl_80529DEC.unk_0x24C = 0;
    }
}
