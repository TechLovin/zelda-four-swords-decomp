/* Functions from 0x8024FF54 to 0x8024FFC8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xD94];
    /* 0xD94 */ s32 unk_0xD94;
    /* 0xD98 */ u8 unk_0xD98[0xDA4 - 0xD98];
    /* 0xDA4 */ s32 unk_0xDA4;
    /* 0xDA8 */ s32 unk_0xDA8;
    /* 0xDAC */ s32 unk_0xDAC;
} UnkPlayer;

s32 fn_8024FF54(UnkPlayer* player) {
    s32 value = player->unk_0xDAC;
    s32 result = -1;

    if (value >= 0) {
        result = value;
    }
    return result;
}

s32 fn_8024FF6C(UnkPlayer* player) {
    s32 value = player->unk_0xDA4;
    s32 result = -1;

    if (value >= 0) {
        result = value;
    }
    return result;
}

s32 fn_8024FF84(UnkPlayer* player) {
    s32 value = player->unk_0xD94;
    s32 result = -1;

    if (value >= 0) {
        result = value;
    }
    return result;
}

void fn_8024FF9C(UnkPlayer* player, s32 arg1) {
    if (player->unk_0xD94 == arg1) {
        player->unk_0xD94 = -1;
    }
}

void fn_8024FFB4(UnkPlayer* player, s32 arg1) {
    if (player->unk_0xD94 < 0) {
        player->unk_0xD94 = arg1;
    }
}

