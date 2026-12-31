// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Player_8024F54C {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x3B4 - 0x8];
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 unk_0x3B8[0xD60 - 0x3B8];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} Player_8024F54C;

extern void* lbl_8053AF80;

extern u8 fn_8030381C(s32 index);
extern void fn_803037D4(s32 index, s32 arg1);
extern void fn_80458F04(void* arg0, u32 arg1);

static inline s32 getPlayerIndex(Player_8024F54C* player) {
    return player->unk_0xD60 >= 0 ? player->unk_0xD60 : player->mIndex;
}
