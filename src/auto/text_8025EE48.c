// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xD64];
    /* 0x0D64 */ u8 unk_0xD64;
    /* 0x0D65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0x0D68 */ s32 unk_0xD68;
    /* 0x0D6C */ u8 unk_0xD6C[0xD70 - 0xD6C];
    /* 0x0D70 */ s32 unk_0xD70;
} UnkPlayer;

u8 fn_80241230(UnkPlayer* player);
u8 fn_802413E8(UnkPlayer* player);
u8 fn_8024BBB0(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 arg1);
u8 fn_80270A8C(UnkPlayer* player);

static inline u8 UnkPlayer_isUnk0xD64Set(UnkPlayer* player) {
    return player->unk_0xD64 == 1;
}

static inline u8 UnkPlayer_isUnk0xD68Set(UnkPlayer* player) {
    if (((player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) || player->unk_0xD68 >= 0) && player->unk_0xD64 == 0) {
        return TRUE;
    }
    return FALSE;
}

u8 fn_8025EE48(UnkPlayer* player, s32 arg1) {
    u8 isSet;

    if (fn_80270A8C(player)) {
        return FALSE;
    }
    isSet = UnkPlayer_isUnk0xD64Set(player);
    if (isSet) {
        return FALSE;
    }
    isSet = UnkPlayer_isUnk0xD68Set(player);
    if (isSet) {
        return FALSE;
    }
    if (fn_8024BBB0(player)) {
        return FALSE;
    }
    if (fn_80241230(player)) {
        return FALSE;
    }
    if (fn_802413E8(player)) {
        return FALSE;
    }
    if (player->unk_0xD68 < 0 && fn_80251AEC(player, 0x19)) {
        player->unk_0xD68 = arg1;
        return TRUE;
    }
    return FALSE;
}
