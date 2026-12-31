// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(f32 x, f32 y) const { return x >= x0 && y >= y0 && x < x1 && y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0xDA4 - 0x3E0];
    /* 0xDA4 */ s32 unk_0xDA4; // negative: not set
};

extern "C" {
extern const Vec2f lbl_8046BD48[]; // offset in front of the player for each direction

u8 fn_802413F0(UnkPlayer* player);
u8 fn_8024FEFC(UnkPlayer* player);
s32 fn_8024FF6C(UnkPlayer* player);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_802728AC(UnkPlayer* player, const TBox2* box, s32 layer, s32 arg3) {
    if (!fn_802413F0(player)) {
        return FALSE;
    }
    if (layer != player->mLayer) {
        return FALSE;
    }
    if (fn_8024FF6C(player) >= 0 && arg3 != fn_8024FF6C(player)) {
        return FALSE;
    }
    if (!fn_8024FEFC(player)) {
        return FALSE;
    }

    f32 x = player->mPos.x;
    f32 y = player->mPos.y;
    x += lbl_8046BD48[player->mDirection].x;
    y += lbl_8046BD48[player->mDirection].y;
    if (!box->isInside(x, y)) {
        return FALSE;
    }

    if (player->unk_0xDA4 < 0) {
        player->unk_0xDA4 = arg3;
    }
    return TRUE;
}
#pragma cplusplus reset
