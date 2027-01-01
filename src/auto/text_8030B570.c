// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
};

struct UnkCamera {
    /* 0x000 */ u8 unk_0x000[0x288];
    /* 0x288 */ s32 mPlayer;
    /* 0x28C */ s32 mLayer;
    /* 0x290 */ u8 unk_0x290[0x298 - 0x290];
    /* 0x298 */ s32 mOffsetX;
    /* 0x29C */ s32 mOffsetY;
    /* 0x2A0 */ s32 mRight;
    /* 0x2A4 */ s32 mLeft;
    /* 0x2A8 */ s32 mBottom;
    /* 0x2AC */ s32 mTop;
    /* 0x2B0 */ s32 unk_0x2B0; // player
    /* 0x2B4 */ s32 unk_0x2B4; // player
};

extern "C" {
s32 fn_8022EA0C(s32 player);
u8 fn_80234950(s32 player);
u8 fn_80234ECC(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
UnkScene* fn_802D6A9C(void);
}
#pragma cplusplus reset
