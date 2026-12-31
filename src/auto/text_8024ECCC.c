// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0xC04];
    /* 0x0C04 */ s32 unk_0xC04;
    /* 0x0C08 */ u8 unk_0xC08[0xD60 - 0xC08];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

void fn_8023619C(s32 index, s32 arg1);
void fn_802702C4(UnkPlayer* player);

