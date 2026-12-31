// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_803D3C90 {
    /* 0x0000 */ u8 unk_0x00[0x50];
    /* 0x0050 */ u32 unk_0x50;
    /* 0x0054 */ u32 unk_0x54;
    /* 0x0058 */ u8 unk_0x58[0x216C - 0x58];
    /* 0x216C */ u8 unk_0x216C;
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E[0x2170 - 0x216E];
    /* 0x2170 */ u8 unk_0x2170;
    /* 0x2171 */ u8 unk_0x2171[0x2177 - 0x2171];
    /* 0x2177 */ u8 unk_0x2177;
} UnkStruct_803D3C90;

extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;

u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_80458880(void* self, u32 arg1, s8 arg2);

