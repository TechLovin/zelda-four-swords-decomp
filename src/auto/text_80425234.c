// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_80529DEC {
    /* 0x00 */ u8 pad_0x00[0xE8];
    /* 0xE8 */ s32 unk_0xE8[4]; // per player
} UnkStruct_80529DEC;

typedef struct UnkStruct_80425128 {
    /* 0x000 */ u8 pad_0x000[0x178];
    /* 0x178 */ s32 unk_0x178[4]; // per player
    /* 0x188 */ u8 pad_0x188[0x1F8 - 0x188];
    /* 0x1F8 */ s16 unk_0x1F8[4]; // per player
    /* 0x200 */ s16 unk_0x200[4]; // per player
    /* 0x208 */ u8 pad_0x208[0x257 - 0x208];
    /* 0x257 */ u8 unk_0x257; // one bit per player
} UnkStruct_80425128;

extern UnkStruct_80529DEC lbl_80529DEC;

s32 fn_8022F3DC(s32 player); // leader of a player, -1 if none
u8 fn_8022F514(s32 player);
void fn_80230FD0(s32 index, s32 arg1);
s32 fn_80236100(s32 player);
void fn_8023619C(s32 player, s32 amount);
s32 fn_80236228(s32 player);
void fn_802362C4(s32 player, s32 amount);
