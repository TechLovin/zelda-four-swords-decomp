/* Functions from 0x8024B24C to 0x8024B274, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkBF0 {
    u8 unk_0x0[0x98];
    u8 unk_0x98;
    u8 unk_0x99;
} UnkBF0;

typedef struct UnkPlayer {
    u8 unk_0x0[0xBF0];
    UnkBF0* unk_0xBF0;
} UnkPlayer;

BOOL fn_8024B24C(UnkPlayer* player) {
    UnkBF0* temp = player->unk_0xBF0;

    return temp->unk_0x98 || temp->unk_0x99;
}
