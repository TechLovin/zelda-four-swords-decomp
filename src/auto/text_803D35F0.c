// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803D35F0 {
    /* 0x0000 */ u8 unk_0x0[0x54];
    /* 0x0054 */ s32 unk_0x54;
    /* 0x0058 */ u8 unk_0x58[0x82 - 0x58];
    /* 0x0082 */ s16 unk_0x82;
    /* 0x0084 */ u8 unk_0x84[0x216C - 0x84];
    /* 0x216C */ u8 unk_0x216C;
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E[0x2170 - 0x216E];
    /* 0x2170 */ u8 mCursor;
    /* 0x2171 */ u8 unk_0x2171; // copy of mCursor
    /* 0x2172 */ u8 unk_0x2172[0x2177 - 0x2172];
    /* 0x2177 */ u8 unk_0x2177;
} UnkStruct_803D35F0;

extern void* lbl_8053AD30;
extern void* lbl_8053AF80;

u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_80458880(void* self, u32 arg1, s8 arg2);
