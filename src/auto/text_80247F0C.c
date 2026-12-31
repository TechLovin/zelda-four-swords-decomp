/* Functions from 0x80247F0C to 0x80247F58, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0xC8C];
    /* 0x0C8C */ f32 unk_0xC8C; /* climbs back to 1.0f once unk_0xC9C runs out */
    /* 0x0C90 */ u8 unk_0xC90[0xC9C - 0xC90];
    /* 0x0C9C */ s32 unk_0xC9C; /* countdown */
} UnkPlayer;

extern const f32 lbl_80540030; /* 1.0f */
extern const f32 lbl_80540038; /* 0.05f */

void fn_80247F0C(UnkPlayer* player) {
    if (player->unk_0xC9C > 0) {
        player->unk_0xC9C--;
        return;
    }
    if (player->unk_0xC8C < lbl_80540030) {
        player->unk_0xC8C += lbl_80540038;
        if (player->unk_0xC8C >= lbl_80540030) {
            player->unk_0xC8C = lbl_80540030;
        }
    }
}
