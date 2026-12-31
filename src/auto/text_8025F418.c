/* Functions from 0x8025F418 to 0x8025F484, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0xD64];
    /* 0xD64 */ u8 unk_0xD64;
    /* 0xD65 */ u8 unk_0xD65[0xD68 - 0xD65];
    /* 0xD68 */ s32 unk_0xD68; /* actor id, -1 = none */
    /* 0xD6C */ u8 unk_0xD6C[0xD70 - 0xD6C];
    /* 0xD70 */ s32 unk_0xD70; /* 0-3 when valid */
} UnkPlayer;

u8 fn_8025F418(UnkPlayer* player) {
    if (player->unk_0xD70 >= 0 && player->unk_0xD70 < 4 && player->unk_0xD64 == 0) {
        return TRUE;
    }
    return FALSE;
}

u8 fn_8025F448(UnkPlayer* player) {
    if (((player->unk_0xD70 >= 0 && player->unk_0xD70 < 4) || player->unk_0xD68 >= 0) && player->unk_0xD64 == 0) {
        return TRUE;
    }
    return FALSE;
}

