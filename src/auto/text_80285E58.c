// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xDB0];
    /* 0x0DB0 */ s32 unk_0xDB0[80]; // negative: free slot
    /* 0x0EF0 */ u8 unk_0xEF0[0x1030 - 0xEF0];
    /* 0x1030 */ s32 unk_0x1030[80]; // layer of each box
    /* 0x1170 */ u8 unk_0x1170[0x11F4 - 0x1170];
    /* 0x11F4 */ s32 unk_0x11F4; // updates left to skip
} UnkPlayer;

void fn_802870C8(UnkPlayer* player);
void fn_80265E88(UnkPlayer* player);
void fn_8024CA20(UnkPlayer* player);
