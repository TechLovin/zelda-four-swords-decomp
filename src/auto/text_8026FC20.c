// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xBAC];
    /* 0xBAC */ s32 unk_0xBAC;
} UnkPlayer;

s32 fn_8023A1A4(s32 index);
s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240808(UnkPlayer* player);  // has a leader

s32 fn_8026FC20(UnkPlayer* player) {
    if (fn_80240808(player)) {
        return fn_8023A1A4(fn_80240644(player));
    }
    return player->unk_0xBAC;
}
