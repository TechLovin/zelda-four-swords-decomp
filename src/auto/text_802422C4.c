/* Functions from 0x802422C4 to 0x802422D0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkBF0 {
    /* 0x00 */ u8 unk_0x0[0x14];
    /* 0x14 */ u8 unk_0x14[0x84];
    /* 0x98 */ u8 unk_0x98;
} UnkBF0;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0xBF0];
    /* 0xBF0 */ UnkBF0* unk_0xBF0;
} UnkPlayer;

u8* fn_802422C4(UnkPlayer* player) {
    return player->unk_0xBF0->unk_0x14;
}
