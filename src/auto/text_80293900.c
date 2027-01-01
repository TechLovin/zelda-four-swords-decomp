// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Partial player layout: only the fields used here */
typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 unk_0x3DC; // direction
    /* 0x03E0 */ u8 unk_0x3E0[0x3E8 - 0x3E0];
    /* 0x03E8 */ s32 unk_0x3E8; // direction
    /* 0x03EC */ u8 unk_0x3EC[0x3FC - 0x3EC];
    /* 0x03FC */ u8 unk_0x3FC; // frame counter
    /* 0x03FD */ u8 unk_0x3FD[0x464 - 0x3FD];
    /* 0x0464 */ s32 unk_0x464; // countdown timer
    /* 0x0468 */ u8 unk_0x468[0xCE0 - 0x468];
    /* 0x0CE0 */ s32 unk_0xCE0;
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8[0xCF4 - 0xCE8];
    /* 0x0CF4 */ s32 unk_0xCF4;
    /* 0x0CF8 */ u8 unk_0xCF8[0x124D - 0xCF8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

s32 fn_80237774(s32 index);
s32 fn_80240644(UnkPlayer* player); // leader of a player
u8 fn_80240670(UnkPlayer* player);
u8 fn_80240808(UnkPlayer* player); // has a leader
void fn_80241454(UnkPlayer* player, s8 arg1);
s32 fn_8024189C(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
u8 fn_80251AEC(UnkPlayer* player, s32 state); // requests a state change
u8 fn_8025F684(UnkPlayer* player);
u8 fn_80303750(s32 index);
void fn_803037D4(s32 index, s32 arg1);

extern const f32 lbl_805405B4; // 0.0f
extern const f32 lbl_8054061C; // 4.0f

static inline void setDirection(UnkPlayer* player, s32 direction) {
    player->unk_0x3DC = direction;
    player->unk_0x3E8 = direction;
}

void fn_80293900(UnkPlayer* player) {
    s32 count;
    s32 step;

    if (player->unk_0x3FC < 60) {
        if (fn_80240670(player)) {
            player->unk_0x3FC = 60;
        } else {
            player->unk_0x3FC++;
        }
    }

    if (fn_80240670(player) ||
        ((player->mLayer == 0 || player->unk_0xCE4 == player->unk_0xCE0 || !fn_80303750(player->mIndex)) &&
         player->unk_0x3FC >= 60)) {
        if (player->unk_0x3FC == 60) {
            if (player->mLayer < 8) {
                fn_8024F0E8(player, 0x20021);
            } else {
                fn_803037D4(player->mIndex, 0xD);
            }
        }
        player->unk_0x3FC++;
        fn_80241454(player, 1);

        player->mPos.z -= 4.0f;
        if (player->mPos.z <= 0.0f) {
            player->mPos.z = 0.0f;
            player->unk_0x124D = 0;

            if (fn_80240808(player)) {
                count = fn_80237774(fn_80240644(player));
            } else {
                count = fn_8024189C(player);
            }

            if (count <= 0) {
                fn_80251AEC(player, 0x33);
            } else if (fn_8025F684(player)) {
                if (fn_80251AEC(player, 0x12) && player->unk_0xCF4 == 9) {
                    player->unk_0x464 = 180;
                }
            } else {
                if (fn_80251AEC(player, 0) && player->unk_0xCF4 == 9) {
                    player->unk_0x464 = 180;
                }
            }
        }

        step = (player->unk_0x3FC >> 2) & 3;
        if (step == 0) {
            setDirection(player, 2);
        } else if (step == 1) {
            setDirection(player, 1);
        } else if (step == 2) {
            setDirection(player, 3);
        } else {
            setDirection(player, 0);
        }
    }
}
