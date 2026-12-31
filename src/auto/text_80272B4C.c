// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x3B4];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x5FC - 0x3B8];
    /* 0x05FC */ TBox2 unk_0x5FC[80];
    /* 0x0AFC */ u8 unk_0xAFC[0xDB0 - 0xAFC];
    /* 0x0DB0 */ s32 unk_0xDB0[80]; // negative: free slot
    /* 0x0EF0 */ u8 unk_0xEF0[0x1030 - 0xEF0];
    /* 0x1030 */ s32 unk_0x1030[80]; // layer of each box
};

extern "C" {
u8 fn_802413F0(UnkPlayer* player);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_80272B4C(UnkPlayer* player, const Vec3f* pos) {
    s32 i;

    for (i = 0; i < 80; i++) {
        if (player->unk_0xDB0[i] >= 0 && fn_802413F0(player) && player->unk_0x1030[i] == player->mLayer &&
            player->unk_0x5FC[i].isInside(*pos)) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma cplusplus reset
