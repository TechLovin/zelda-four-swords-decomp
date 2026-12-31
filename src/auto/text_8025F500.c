/* Functions from 0x8025F500 to 0x8025F5CC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer_8025F500 {
    /* 0x000 */ u8 unk_0x0[0xD64];
    /* 0xD64 */ u8 unk_0xD64;
    /* 0xD65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0xD68 */ s32 unk_0xD68; /* actor id, -1 = none */
    /* 0xD6C */ u8 unk_0xD6C[0xD70 - 0xD6C];
    /* 0xD70 */ s32 unk_0xD70; /* 0-3 when valid */
} UnkPlayer_8025F500;

static inline u8 isUnkD64Set(UnkPlayer_8025F500* player) {
    return player->unk_0xD64 == 1;
}

u8 fn_8025F500(UnkPlayer_8025F500* player) {
    if (isUnkD64Set(player) == TRUE && player->unk_0xD68 >= 0) {
        return TRUE;
    }
    return FALSE;
}

s32 fn_8025F534(UnkPlayer_8025F500* player) {
    s32 index;

    if (player->unk_0xD64 != 1) {
        index = player->unk_0xD70;
        if (index >= 0 && index < 4) {
            return index;
        }
    }
    return -1;
}

s32 fn_8025F55C(UnkPlayer_8025F500* player) {
    s32 index;

    if (isUnkD64Set(player) == TRUE) {
        index = player->unk_0xD70;
        if (index >= 0 && index < 4) {
            return index;
        }
    }
    return -1;
}

u8 fn_8025F590(UnkPlayer_8025F500* player) {
    if (isUnkD64Set(player) == TRUE && player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) {
        return TRUE;
    }
    return FALSE;
}

