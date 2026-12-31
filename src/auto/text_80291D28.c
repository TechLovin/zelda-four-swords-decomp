// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ u8 unk_0x8[0x3F8 - 0x8];
    /* 0x03F8 */ u8 unk_0x3F8;
    /* 0x03F9 */ u8 unk_0x3F9;
    /* 0x03FA */ u8 unk_0x3FA;
    /* 0x03FB */ u8 unk_0x3FB;
    /* 0x03FC */ u8 unk_0x3FC[0x430 - 0x3FC];
    /* 0x0430 */ s32 unk_0x430;
    /* 0x0434 */ u8 unk_0x434[0x44C - 0x434];
    /* 0x044C */ s32 unk_0x44C;
    /* 0x0450 */ u8 unk_0x450[0xCE4 - 0x450];
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0x124D - 0xCE8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

void fn_80241454(UnkPlayer* player, s8 arg1);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_80301CD0(s32 index);

void fn_80291D28(UnkPlayer* player) {
    if (fn_80301CD0(player->mIndex)) {
        return;
    }

    if (player->unk_0xCE4 < 8) {
        if (player->unk_0x430 > 0) {
            player->unk_0x430--;
        }

        player->unk_0x3FB = 3;
        if (player->unk_0x430 <= 90) {
            if (player->unk_0x430 == 90) {
                fn_80241454(player, 1);
            } else if (player->unk_0x430 > 84) {
                player->unk_0x3F9 = (90 - player->unk_0x430) / 2;
            } else {
                player->unk_0x3F9 = ((84 - player->unk_0x430) / 6 & 3) + 3;
            }
        }

        if (player->unk_0x430 == 0) {
            player->unk_0x124D = 0;
            player->unk_0x44C = 5;
            fn_80251AEC(player, 0x4A);
        }
    } else if (player->unk_0x3F8 < 60) {
        player->unk_0x3F8++;
    } else {
        player->unk_0x124D = 0;
        fn_80251AEC(player, 0);
    }
}
