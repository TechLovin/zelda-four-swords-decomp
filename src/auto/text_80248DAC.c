/* Functions from 0x80248DAC to 0x80248DD8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x1217];
    /* 0x1217 */ u8 unk_0x1217;
    /* 0x1218 */ s32 unk_0x1218;
    /* 0x121C */ u8 unk_0x121C[2];
    /* 0x121E */ u8 unk_0x121E;
    /* 0x121F */ u8 unk_0x121F[0x1238 - 0x121F];
    /* 0x1238 */ s32 unk_0x1238;
} UnkPlayer;

void fn_80248DAC(UnkPlayer* player) {
    player->unk_0x121E = 0;
}

void fn_80248DB8(UnkPlayer* player) {
    player->unk_0x1217 = 0;
    player->unk_0x1218 = 3;
}

void fn_80248DCC(UnkPlayer* player) {
    player->unk_0x1238 = 180;
}

