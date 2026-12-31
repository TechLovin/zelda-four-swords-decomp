// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkRect {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 w;
    /* 0xC */ f32 h;
} UnkRect;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x5FC];
    /* 0x05FC */ UnkRect unk_0x5FC[80];
    /* 0x0AFC */ u8 unk_0xAFC[0xDB0 - 0xAFC];
    /* 0x0DB0 */ s32 unk_0xDB0[80];
    /* 0x0EF0 */ u8 unk_0xEF0[0x1030 - 0xEF0];
    /* 0x1030 */ s32 unk_0x1030[80];
} UnkPlayer;

static inline void setRect(UnkRect* rect, f32 x, f32 y, f32 w, f32 h) {
    rect->x = x;
    rect->y = y;
    rect->w = w;
    rect->h = h;
}

u8 fn_80249068(UnkPlayer* player);

u8 fn_80272DCC(UnkPlayer* __restrict player, const UnkRect* __restrict rect, s32 arg2, s32 arg3) {
    s32 i;

    if (fn_80249068(player)) {
        return 0;
    }
    for (i = 0; i < 80; i++) {
        if (player->unk_0xDB0[i] < 0) {
            player->unk_0xDB0[i] = arg3;
            player->unk_0x1030[i] = arg2;
            player->unk_0x5FC[i].x = rect->x;
            player->unk_0x5FC[i].y = rect->y;
            player->unk_0x5FC[i].w = rect->w;
            player->unk_0x5FC[i].h = rect->h;
            return 1;
        }
    }
    return 0;
}
