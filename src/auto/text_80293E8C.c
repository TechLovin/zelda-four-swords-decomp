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
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x2F4 - 0x14];
    /* 0x02F4 */ Vec3f unk_0x2F4;
    /* 0x0300 */ u8 unk_0x300[0x3B4 - 0x300];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x3FC - 0x3B8];
    /* 0x03FC */ u8 mTimer;
    /* 0x03FD */ u8 unk_0x3FD[0x458 - 0x3FD];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0xCE4 - 0x459];
    /* 0x0CE4 */ s32 unk_0xCE4; // layer
    /* 0x0CE8 */ u8 unk_0xCE8[0xCF4 - 0xCE8];
    /* 0x0CF4 */ s32 mState;
    /* 0x0CF8 */ u8 unk_0xCF8[0x124D - 0xCF8];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

extern const f32 lbl_805405A8; // 16.0f
extern const f32 lbl_805405B4;

void fn_80248004(UnkPlayer* player, s32 arg1, u8 arg2);
s32 fn_802486A0(UnkPlayer* player);
void fn_8024BAEC(UnkPlayer* player);
s32 fn_8024EFA0(UnkPlayer* player, s32 arg1);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline u8 isLayerUnk131DF(s32 layer) {
    return UnkScene_getUnk131DF(fn_802D6A9C(), layer);
}

void fn_80293E8C(UnkPlayer* player) {
    player->unk_0x124D = 1;
    player->mPos.z = lbl_805405B4;
    player->unk_0x458 = 0;
    fn_8024F0E8(player, 0x10003);
    fn_8024F0E8(player, 0x2002D);

    if (player->mLayer > 8 && player->unk_0xCE4 > 8 && isLayerUnk131DF(player->mLayer) &&
        isLayerUnk131DF(player->unk_0xCE4) && player->unk_0xCE4 != player->mLayer) {
        player->mTimer = 58;
    }

    player->unk_0x2F4.x = player->mPos.x;
    player->unk_0x2F4.y = player->mPos.y;
    player->unk_0x2F4.z = player->mPos.z;
    player->unk_0x2F4.z += lbl_805405A8;

    if (player->mState == 0x24 && player->mLayer >= 8 && player->unk_0xCE4 < 8) {
        fn_8024EFA0(player, 0);
    }

    if (fn_802486A0(player) != 4) {
        if (fn_802486A0(player) != 5) {
            fn_80248004(player, 5, 1);
        }
        fn_8024BAEC(player);
    }
}
