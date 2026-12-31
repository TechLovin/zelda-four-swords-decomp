/* Functions from 0x8026152C to 0x80261750, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0xD84];
    /* 0x0D84 */ s32 unk_0xD84;
    /* 0x0D88 */ u8 unk_0xD88[0x494];
    /* 0x121C */ u8 unk_0x121C;
} UnkPlayer;

void fn_8026173C(UnkPlayer* player) {
    player->unk_0x121C = 0;
    player->unk_0xD84 = 0x14;
}
