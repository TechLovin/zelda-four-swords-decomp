/* Functions from 0x8024F630 to 0x8024F63C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkBF0 {
    u8 unk_0x0[0xB4];
    u8 unk_0xB4;
} UnkBF0;

typedef struct UnkPlayer {
    u8 unk_0x0[0xBF0];
    UnkBF0* unk_0xBF0;
} UnkPlayer;

u8 fn_8024F630(UnkPlayer* player) {
    return player->unk_0xBF0->unk_0xB4;
}
