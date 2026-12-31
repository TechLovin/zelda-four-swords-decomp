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
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f unk_0x8; // position
    /* 0x0014 */ u8 unk_0x14[0x2F4 - 0x14];
    /* 0x02F4 */ Vec3f unk_0x2F4;
    /* 0x0300 */ u8 unk_0x300[0x3FC - 0x300];
    /* 0x03FC */ u8 unk_0x3FC; // frame counter, stops at 60
    /* 0x03FD */ u8 unk_0x3FD[0xCE0 - 0x3FD];
    /* 0x0CE0 */ s32 unk_0xCE0;
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0xCF0 - 0xCE8];
    /* 0x0CF0 */ u8 unk_0xCF0;
    /* 0x0CF1 */ u8 unk_0xCF1[0x124D - 0xCF1];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern const f32 lbl_805405A8; // 16.0f

u8 fn_80240670(UnkPlayer* player);
s32 fn_8024189C(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_8025F684(UnkPlayer* player);
u8 fn_80303750(s32 player);
void fn_803037D4(s32 index, s32 arg1);

void fn_80292820(UnkPlayer* player) {
    u8 changed;

    if (player->unk_0x3FC < 60) {
        player->unk_0x3FC++;
    }

    if ((player->unk_0xCE4 == player->unk_0xCE0 || fn_80240670(player) || !fn_80303750(player->mIndex)) &&
        player->unk_0x3FC >= 60) {
        player->unk_0x124D = 0;
        if (fn_8024189C(player) <= 0) {
            changed = fn_80251AEC(player, 0x33);
        } else if (player->unk_0xCF0 == 1) {
            changed = fn_80251AEC(player, 0x3E);
        } else if (fn_8025F684(player)) {
            changed = fn_80251AEC(player, 0x12);
        } else {
            changed = fn_80251AEC(player, 0);
        }
        if (changed) {
            fn_803037D4(player->mIndex, 0xD);
        }
    }

    player->unk_0x2F4.x = player->unk_0x8.x;
    player->unk_0x2F4.y = player->unk_0x8.y;
    player->unk_0x2F4.z = player->unk_0x8.z;
    player->unk_0x2F4.z += lbl_805405A8;
}
