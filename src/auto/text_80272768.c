// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ Vec2f mPos;
    /* 0x010 */ u8 unk_0x10[0x3B4 - 0x10];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3DC - 0x3B8];
    /* 0x3DC */ s32 mDirection;
    /* 0x3E0 */ u8 unk_0x3E0[0xD94 - 0x3E0];
    /* 0xD94 */ s32 unk_0xD94;
} UnkPlayer;

extern const Vec2f lbl_8046BD68[4]; // offset in front of the player, by direction

u8 fn_802413F0(UnkPlayer* player);
s32 fn_8024FF84(UnkPlayer* player);
u8 fn_80250D30(UnkPlayer* player);

static inline u8 UnkRect_contains(const UnkRect* rect, f32 x, f32 y) {
    u8 result = FALSE;

    if (x >= rect->left && y >= rect->top && x < rect->right && y < rect->bottom) {
        result = TRUE;
    }
    return result;
}

u8 fn_80272768(UnkPlayer* player, const UnkRect* rect, s32 layer, s32 arg3) {
    f32 x;
    f32 y;

    if (!fn_802413F0(player)) {
        return 0;
    }
    if (layer != player->mLayer) {
        return 0;
    }
    if (fn_8024FF84(player) >= 0 && arg3 != fn_8024FF84(player)) {
        return 0;
    }
    if (!fn_80250D30(player)) {
        return 0;
    }
    x = player->mPos.x;
    y = player->mPos.y;
    x += lbl_8046BD68[player->mDirection].x;
    y += lbl_8046BD68[player->mDirection].y;
    if (!UnkRect_contains(rect, x, y)) {
        return 0;
    }
    if (player->unk_0xD94 < 0) {
        player->unk_0xD94 = arg3;
    }
    return 1;
}
