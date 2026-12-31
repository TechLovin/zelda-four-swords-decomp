/* Functions from 0x802517E4 to 0x80251AEC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkBF0 {
    /* 0x00 */ u8 unk_0x0[0x48];
    /* 0x48 */ u8 unk_0x48[8];
} UnkBF0;

typedef struct Player {
    /* 0x000 */ u8 unk_0x0[0xBF0];
    /* 0xBF0 */ UnkBF0* unk_0xBF0;
} Player;

u8 fn_8025196C(Player* player, int index) {
    return player->unk_0xBF0->unk_0x48[index];
}
