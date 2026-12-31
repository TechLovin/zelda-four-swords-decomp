/* Functions from 0x80284DD0 to 0x80284E04, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0[0x458];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 pad_0x459[0xD94 - 0x459];
    /* 0x0D94 */ s32 unk_0xD94;
    /* 0x0D98 */ s32 unk_0xD98;
    /* 0x0D9C */ s32 unk_0xD9C;
    /* 0x0DA0 */ u8 pad_0xDA0[0xDA4 - 0xDA0];
    /* 0x0DA4 */ s32 unk_0xDA4;
    /* 0x0DA8 */ u8 pad_0xDA8[0x1170 - 0xDA8];
    /* 0x1170 */ s32 unk_0x1170;
} UnkPlayer;

void fn_80284DD0(UnkPlayer* player) {
    player->unk_0x458 = 0;
    player->unk_0xDA4 = -1;
}

void fn_80284DE4(UnkPlayer* player) {
    player->unk_0xD94 = -1;
    player->unk_0xD9C = -1;
    player->unk_0xD98 = 0;
    player->unk_0x1170 = 60;
}

