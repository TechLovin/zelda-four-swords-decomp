// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4; /* player index */
    /* 0x0008 */ u8 unk_0x8[0xBF8 - 0x8];
    /* 0x0BF8 */ s32 unk_0xBF8; /* upper limit of unk_0xBFC */
    /* 0x0BFC */ s32 unk_0xBFC;
    /* 0x0C00 */ u8 unk_0xC00[0xD35 - 0xC00];
    /* 0x0D35 */ u8 unk_0xD35;
    /* 0x0D36 */ u8 unk_0xD36[0x1240 - 0xD36];
    /* 0x1240 */ s32 unk_0x1240; /* state */
    /* 0x1244 */ s32 unk_0x1244;
} UnkPlayer;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x7F];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x2];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_802376D8(s32 index);
s32 fn_80240644(UnkPlayer* player); /* leader of a player */
u8 fn_80240808(UnkPlayer* player);  /* has a leader */

static inline u8 UnkPlayer_isState33Or34(UnkPlayer* player) {
    if (player->unk_0x1244 == 0x33 || player->unk_0x1240 == 0x33 || player->unk_0x1240 == 0x34) {
        return TRUE;
    }
    return FALSE;
}

/* same as fn_80270DDC */
static inline void UnkPlayer_addUnkBFC(UnkPlayer* player, s32 amount, u8 arg2) {
    s32 old;

    if (player->unk_0xD35 != 0) {
        return;
    }
    if (lbl_8053AAF8->unk_0x7F == 0 && (lbl_8053AAF8->unk_0x82 & (u8)(1 << player->unk_0x4))) {
        if (player->unk_0xBFC <= 0 || UnkPlayer_isState33Or34(player)) {
            return;
        }
    }
    /* hangs if the value can't be changed */
    old = player->unk_0xBFC;
    player->unk_0xBFC = old + 1;
    if (player->unk_0xBFC == old) {
        while (TRUE) {
        }
    }
    player->unk_0xBFC = old;
    if (fn_80240808(player)) {
        player->unk_0xBFC = fn_802376D8(fn_80240644(player));
    } else {
        player->unk_0xBFC += amount;
    }
    if (player->unk_0xBFC > player->unk_0xBF8) {
        player->unk_0xBFC = player->unk_0xBF8;
    }
    player->unk_0xD35 = arg2;
}

void fn_80270F00(UnkPlayer* player, s32 arg1) {
    s32 amount;
    s32 old;

    player->unk_0xBF8 += arg1;
    if (player->unk_0xBF8 > 0x20) {
        player->unk_0xBF8 = 0x20;
    }
    amount = player->unk_0xBF8;
    if (player->unk_0xD35 != 0) {
        return;
    }
    if (lbl_8053AAF8->unk_0x7F == 0 && (lbl_8053AAF8->unk_0x82 & (u8)(1 << player->unk_0x4))) {
        u8 isState;

        if (player->unk_0xBFC <= 0) {
            return;
        }
        isState = UnkPlayer_isState33Or34(player);
        if (isState) {
            return;
        }
    }
    /* hangs if the value can't be changed */
    old = player->unk_0xBFC;
    player->unk_0xBFC = old + 1;
    if (player->unk_0xBFC == old) {
        while (TRUE) {
        }
    }
    player->unk_0xBFC = old;
    if (fn_80240808(player)) {
        player->unk_0xBFC = fn_802376D8(fn_80240644(player));
    } else {
        player->unk_0xBFC += amount;
    }
    if (player->unk_0xBFC > player->unk_0xBF8) {
        player->unk_0xBFC = player->unk_0xBF8;
    }
    player->unk_0xD35 = 0;
}
