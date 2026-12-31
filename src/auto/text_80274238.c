// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct UnkBox {
    void move(f32 x, f32 y) {
        left += x;
        top += y;
        right += x;
        bottom += y;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
};

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
};

struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x492 - 0x3B8];
    /* 0x492 */ u8 unk_0x492;
};

extern "C" {
u8 fn_802413F0(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
u8 fn_802738F0(UnkPlayer* player, UnkBox* box, Vec2f* pos, s32 arg3, s32 arg4);
u8 fn_80273FB8(UnkPlayer* player, const UnkBox* box, s32 layer, Vec2f* pos);
}

static inline UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();
    if (layer < 8) {
        return &scene->unk_0xCC;
    } else {
        return &scene->unk_0xDC;
    }
}
