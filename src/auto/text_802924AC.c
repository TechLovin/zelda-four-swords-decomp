// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x4];
    /* 0x0004 */ s32 unk_0x0004; /* player number */
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x0014[0x3F8 - 0x14];
    /* 0x03F8 */ u8 unk_0x03F8; /* animation timer, 0-23 */
    /* 0x03F9 */ u8 unk_0x03F9; /* animation frame, 0-3 */
    /* 0x03FA */ u8 unk_0x03FA[0x3FC - 0x3FA];
    /* 0x03FC */ u8 unk_0x03FC; /* timer */
    /* 0x03FD */ u8 unk_0x03FD[0xCE0 - 0x3FD];
    /* 0x0CE0 */ s32 unk_0x0CE0;
    /* 0x0CE4 */ s32 unk_0x0CE4;
    /* 0x0CE8 */ u8 unk_0x0CE8[0x124D - 0xCE8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern const f64 lbl_80540638; /* 1.0 */

u8 fn_80240670(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_80303750(s32 player);
void fn_803037D4(s32 player, s32 arg1);

void fn_802924AC(UnkPlayer* player) {
    player->unk_0x03F8++;
    if (player->unk_0x03F8 >= 24) {
        player->unk_0x03F8 = 0;
    }
    player->unk_0x03F9 = player->unk_0x03F8 / 6;
    if (player->unk_0x03FC < 60) {
        player->unk_0x03FC++;
    }
    if (player->unk_0x0CE4 == player->unk_0x0CE0 || fn_80240670(player) || !fn_80303750(player->unk_0x0004)) {
        if (player->unk_0x03FC >= 60) {
            if (player->unk_0x03FC >= 92) {
                player->unk_0x124D = 0;
                if (fn_80251AEC(player, 0x4B) && player->unk_0x0CE4 >= 8) {
                    fn_803037D4(player->unk_0x0004, 0xD);
                }
            } else if (player->unk_0x03FC < 92) {
                player->mPos.y += lbl_80540638;
                player->unk_0x03FC++;
            }
        }
    }
}
