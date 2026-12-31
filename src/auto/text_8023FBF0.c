/* Functions from 0x8023FBF0 to 0x8023FC5C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x000 */ u8 pad_0x000[0x42C];
    /* 0x42C */ u8 unk_0x42C;
    /* 0x42D */ u8 unk_0x42D;
    /* 0x42E */ u8 pad_0x42E[0x494 - 0x42E];
    /* 0x494 */ s32 unk_0x494;
    /* 0x498 */ u8 unk_0x498;
    /* 0x499 */ u8 pad_0x499[0xBEC - 0x499];
    /* 0xBEC */ s32 unk_0xBEC;
    /* 0xBF0 */ u8 pad_0xBF0[0xCA8 - 0xBF0];
    /* 0xCA8 */ s32 unk_0xCA8;
    /* 0xCAC */ u8 pad_0xCAC[0xD2D - 0xCAC];
    /* 0xD2D */ u8 unk_0xD2D;
} UnkPlayer;

void fn_8023FBF0(UnkPlayer* player) {
    if (player->unk_0x42C != 0) {
        player->unk_0x42D = 1;
    }
}

u8 fn_8023FC08(UnkPlayer* player) {
    return player->unk_0x42C;
}

void fn_8023FC10(UnkPlayer* player, s32 arg1) {
    if (player->unk_0xCA8 < arg1) {
        player->unk_0xCA8 = arg1;
    }
}

s32 fn_8023FC24(UnkPlayer* player) {
    return player->unk_0xBEC;
}

s32 fn_8023FC2C(UnkPlayer* player) {
    if (player->unk_0xD2D == 1) {
        return 0;
    }
    return player->unk_0x498 == 0 ? 0 : player->unk_0x494;
}

