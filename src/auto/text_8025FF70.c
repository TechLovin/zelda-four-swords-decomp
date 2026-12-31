// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0xD64];
    /* 0xD64 */ u8 unk_0xD64;
    /* 0xD65 */ u8 unk_0xD65[0xD6C - 0xD65];
    /* 0xD6C */ u32 unk_0xD6C; /* four-character code, 'NULL' = none */
    /* 0xD70 */ s32 unk_0xD70; /* 0-3 when valid */
} UnkPlayer;

u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */

static inline u8 isUnkD64Set(UnkPlayer* player) {
    return player->unk_0xD64 == 1;
}

static inline u8 hasTarget(UnkPlayer* player) {
    if (isUnkD64Set(player) == TRUE && player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) {
        return TRUE;
    }
    return FALSE;
}

u8 fn_8025FF70(UnkPlayer* player) {
    if (!hasTarget(player)) {
        return FALSE;
    }
    fn_80251AEC(player, 0);
    player->unk_0xD64 = 0;
    player->unk_0xD70 = -1;
    player->unk_0xD6C = 'NULL';
    return TRUE;
}
