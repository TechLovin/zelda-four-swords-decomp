// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 pad_0x00[0x74];
    /* 0x74 */ s16 unk_0x74;
    /* 0x76 */ s16 unk_0x76;
} UnkStruct_8050DB0C;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 pad_0x000[0xD8];
    /* 0x0D8 */ s32 unk_0xD8[4]; // per player: displayed health
    /* 0x0E8 */ s32 unk_0xE8[4]; // per player
    /* 0x0F8 */ u8 pad_0x0F8[0x24A - 0xF8];
    /* 0x24A */ u8 unk_0x24A; // one bit per player
} UnkStruct_80529DEC;

// Same object as in text_80425128.c
typedef struct UnkStruct_80425128 {
    /* 0x000 */ u8 pad_0x000[0x168];
    /* 0x168 */ s32 unk_0x168[4]; // per player: frames until unk_0xD8 moves
    /* 0x178 */ s32 unk_0x178[4]; // per player: frames until unk_0xE8 moves
    /* 0x188 */ u8 pad_0x188[0x1A8 - 0x188];
    /* 0x1A8 */ s32 unk_0x1A8[4]; // per player
    /* 0x1B8 */ s32 unk_0x1B8[4]; // per player: previous unk_0x1A8
    /* 0x1C8 */ s32 unk_0x1C8[4]; // per player
    /* 0x1D8 */ u8 pad_0x1D8[0x1E8 - 0x1D8];
    /* 0x1E8 */ s16 unk_0x1E8[4]; // per player
    /* 0x1F0 */ u8 pad_0x1F0[0x1F8 - 0x1F0];
    /* 0x1F8 */ s16 unk_0x1F8[4]; // per player: sounds left to play
    /* 0x200 */ s16 unk_0x200[4]; // per player: frames until the next sound
    /* 0x208 */ u8 pad_0x208[0x256 - 0x208];
    /* 0x256 */ u8 unk_0x256; // one bit per player
    /* 0x257 */ u8 unk_0x257; // one bit per player
} UnkStruct_80425128;

extern UnkStruct_8050DB0C lbl_8050DB0C;
extern UnkStruct_80529DEC lbl_80529DEC;

s32 fn_8022F3DC(s32 player); // leader of a player, -1 if none
u8 fn_8022F514(s32 player);
void fn_80230EB8(s32 index, s32 arg1);
void fn_80230FD0(s32 index, s32 arg1);
s32 fn_80236100(s32 index);
s32 fn_80237774(s32 index); // health
s32 fn_80237810(s32 index);
