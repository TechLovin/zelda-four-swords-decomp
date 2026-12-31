// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0 */ u8 unk_0x0[4];
    /* 0x4 */ s32 unk_0x4; // player index
} UnkPlayer;

s32 fn_8023697C(s32 index);
u8 fn_8022E438(s32 index, s32 otherIndex);
BOOL fn_802431B8(UnkPlayer* player) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fn_8023697C(i) >= 0 && fn_8022E438(fn_8023697C(i), player->unk_0x4)) {
            return TRUE;
        }
    }
    return FALSE;
}
