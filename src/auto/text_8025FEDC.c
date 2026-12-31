// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ f32 unk_0x10;
    /* 0x014 */ u8 unk_0x14[0xD64 - 0x14];
    /* 0xD64 */ u8 unk_0xD64;
    /* 0xD65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0xD68 */ s32 unk_0xD68; /* actor id, -1 = none */
    /* 0xD6C */ u8 unk_0xD6C[0xD70 - 0xD6C];
    /* 0xD70 */ s32 unk_0xD70; /* 0-3 when valid */
} UnkPlayer;

extern const f32 lbl_80540150; /* 0.0f */

u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */

/* same test as fn_8025F448 */
static inline u8 hasTarget(UnkPlayer* player) {
    if (((player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) || player->unk_0xD68 >= 0) && player->unk_0xD64 == 0) {
        return TRUE;
    }
    return FALSE;
}

s32 fn_8025FEDC(UnkPlayer* player) {
    if (!hasTarget(player)) {
        return FALSE;
    }
    fn_80251AEC(player, 0);
    player->unk_0xD70 = -1;
    player->unk_0xD68 = -1;
    player->unk_0x10 = lbl_80540150;
    return TRUE;
}
