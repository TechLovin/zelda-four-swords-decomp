// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0[0x4];
    /* 0x0004 */ s32 unk_0x4; /* player index */
    /* 0x0008 */ f32 unk_0x8[3]; /* position */
    /* 0x0014 */ u8 pad_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 unk_0x3B4; /* layer */
    /* 0x03B8 */ u8 pad_0x3B8[0x3DC - 0x3B8];
    /* 0x03DC */ s32 unk_0x3DC; /* direction */
    /* 0x03E0 */ u8 pad_0x3E0[0x3FA - 0x3E0];
    /* 0x03FA */ u8 unk_0x3FA; /* animation timer */
    /* 0x03FB */ u8 unk_0x3FB; /* animation frame */
    /* 0x03FC */ u8 pad_0x3FC[0x11C0 - 0x3FC];
    /* 0x11C0 */ s16 unk_0x11C0; /* angle */
} UnkPlayer;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

extern void* lbl_8053AC98;

u8 fn_8023434C(s32 index);
s32 fn_802486A0(UnkPlayer* player);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
void fn_802765C0(UnkPlayer* player);
void fn_802A20F0(void* self, f32* pos, s32 arg2, s32 layer, s32 arg4, s32 arg5);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

void fn_80274988(UnkPlayer* player) {
    s32 layer;

    player->unk_0x3FA++;
    player->unk_0x11C0 = 0;
    if (fn_802486A0(player) == 3 && !fn_8023434C(player->unk_0x4)) {
        if (player->unk_0x3FA < 3) {
            player->unk_0x3FB = 9;
            player->unk_0x11C0 = -0x6000;
        } else if (player->unk_0x3FA < 7) {
            player->unk_0x3FB = 8;
            player->unk_0x11C0 = -0x7000;
        } else if (player->unk_0x3FA < 8) {
            player->unk_0x3FB = 9;
            player->unk_0x11C0 = -0x6000;
        } else if (player->unk_0x3FA < 9) {
            player->unk_0x3FB = 10;
            player->unk_0x11C0 = -0x4000;
        } else if (player->unk_0x3FA < 10) {
            player->unk_0x3FB = 0;
            player->unk_0x11C0 = -0x2000;
        } else if (player->unk_0x3FA < 31) {
            player->unk_0x3FB = ((player->unk_0x3FA - 10) / 3 + 1) & 7;
            player->unk_0x11C0 = (player->unk_0x3FA - 10) * 0xAAA;
        } else if (player->unk_0x3FA < 34) {
            player->unk_0x3FB = 11;
            player->unk_0x11C0 = (player->unk_0x3FA - 10) * 0xAAA;
        } else {
            player->unk_0x3FB = 11;
            fn_802A20F0(lbl_8053AC98, player->unk_0x8, player->unk_0x4, player->unk_0x3B4, 0, 1);
            fn_80251AEC(player, 0);
        }
    } else {
        if (player->unk_0x3FA < 3) {
            player->unk_0x3FB = 9;
            player->unk_0x11C0 = -0x6000;
        } else if (player->unk_0x3FA < 7) {
            player->unk_0x3FB = 8;
            player->unk_0x11C0 = -0x7000;
        } else if (player->unk_0x3FA < 8) {
            player->unk_0x3FB = 9;
            player->unk_0x11C0 = -0x6000;
        } else if (player->unk_0x3FA < 9) {
            player->unk_0x3FB = 10;
            player->unk_0x11C0 = -0x4000;
        } else if (player->unk_0x3FA < 10) {
            player->unk_0x3FB = 0;
            player->unk_0x11C0 = -0x2000;
        } else if (player->unk_0x3FA < 24) {
            player->unk_0x3FB = ((player->unk_0x3FA - 10) / 2 + 1) & 7;
            player->unk_0x11C0 = (player->unk_0x3FA - 10) * 0x1000;
        } else if (player->unk_0x3FA < 26) {
            player->unk_0x3FB = 11;
            player->unk_0x11C0 = (player->unk_0x3FA - 10) * 0x1000;
        } else {
            player->unk_0x3FB = 11;
            fn_802A20F0(lbl_8053AC98, player->unk_0x8, player->unk_0x4, player->unk_0x3B4, 0, 1);
            fn_80251AEC(player, 0);
        }
    }

    switch (player->unk_0x3DC) {
        case 0:
            break;
        case 1:
            player->unk_0x11C0 += 0x8000;
            break;
        case 2:
            player->unk_0x11C0 += 0x4000;
            break;
        case 3:
            player->unk_0x11C0 -= 0x4000;
            break;
    }

    layer = player->unk_0x3B4;
    if (UnkScene_getUnk131DF(fn_802D6A9C(), layer)) {
        player->unk_0x11C0 = -player->unk_0x11C0;
    }
    fn_802765C0(player);
}
