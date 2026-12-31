// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803D3D50 {
    /* 0x0000 */ u8 unk_0x0[0x54];
    /* 0x0054 */ s32 unk_0x54;
    /* 0x0058 */ u8 unk_0x58[0x216C - 0x58];
    /* 0x216C */ u8 unk_0x216C;
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E[0x2170 - 0x216E];
    /* 0x2170 */ u8 unk_0x2170;
    /* 0x2171 */ u8 unk_0x2171[0x2175 - 0x2171];
    /* 0x2175 */ u8 unk_0x2175;
    /* 0x2176 */ u8 unk_0x2176;
    /* 0x2177 */ u8 unk_0x2177;
} UnkStruct_803D3D50;

extern u8 lbl_8051C1A0[]; // the memory card manager

u32 fn_803B9940(void* self, s32 chan);
void fn_803B9B8C(void* self);
