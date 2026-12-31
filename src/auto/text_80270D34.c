// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 unk_0x0004; // index into lbl_80529DEC.unk_0x1F4
    /* 0x0008 */ u8 unk_0x0008[0xBFC - 0x8];
    /* 0x0BFC */ s32 unk_0x0BFC;
    /* 0x0C00 */ u8 unk_0x0C00[0xC74 - 0xC00];
    /* 0x0C74 */ s32 unk_0x0C74;
} UnkPlayer;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x1F4];
    /* 0x1F4 */ s16 unk_0x1F4[8];
} UnkStruct_80529DEC;

extern UnkStruct_80529DEC lbl_80529DEC;

s32 fn_80237774(s32 player);
s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240808(UnkPlayer* player);  // has a leader
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */

void fn_80270D34(UnkPlayer* player, s32 amount) {
    if (fn_80240808(player)) {
        player->unk_0x0BFC = fn_80237774(fn_80240644(player));
    } else {
        player->unk_0x0BFC -= amount;
    }
    if (player->unk_0x0BFC <= 0) {
        player->unk_0x0BFC = 0;
        fn_80251AEC(player, 0x33);
    }
    if (amount > 0) {
        player->unk_0x0C74 = 0;
        lbl_80529DEC.unk_0x1F4[player->unk_0x0004] = 0;
    }
}
