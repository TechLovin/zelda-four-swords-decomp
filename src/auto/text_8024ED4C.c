// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0xC04];
    /* 0x0C04 */ s32 unk_0xC04;
    /* 0x0C08 */ u8 unk_0xC08[0xD60 - 0xC08];
    /* 0x0D60 */ s32 unk_0xD60; /* index of the player this one follows, or negative */
} UnkPlayer;

void fn_802362C4(s32 index, s32 arg1);
void fn_802702C4(UnkPlayer* player);

void fn_8024ED4C(UnkPlayer* player, s32 arg1) {
    s32 old;

    if (player->unk_0xD60 >= 0) {
        fn_802362C4(player->unk_0xD60, arg1);
        return;
    }
    old = player->unk_0xC04;
    if (old > 9999) {
        while (TRUE) {
        }
    }
    player->unk_0xC04++;
    if (player->unk_0xC04 == old) {
        while (TRUE) {
        }
    }
    player->unk_0xC04 = old;
    if (arg1 >= 0) {
        player->unk_0xC04 += arg1;
        if (player->unk_0xC04 > 9999) {
            player->unk_0xC04 = 9999;
        }
    } else {
        if (player->unk_0xC04 < 0) {
            return;
        }
        if (player->unk_0xC04 + arg1 >= 0) {
            player->unk_0xC04 += arg1;
        } else {
            player->unk_0xC04 = 0;
        }
    }
    if (arg1 == 1) {
        fn_802702C4(player);
    }
}
