// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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
    /* 0x0000 */ u8 unk_0x0[0x5FC];
    /* 0x05FC */ UnkRect mRects[80];
    /* 0x0AFC */ u8 unk_0xAFC[0xCEE - 0xAFC];
    /* 0x0CEE */ u8 unk_0xCEE;
    /* 0x0CEF */ u8 unk_0xCEF[0xDB0 - 0xCEF];
    /* 0x0DB0 */ s32 mRectIds[80]; // negative: free slot
    /* 0x0EF0 */ u8 unk_0xEF0[0x1030 - 0xEF0];
    /* 0x1030 */ s32 mRectLayers[80];
} UnkPlayer;

extern const f32 lbl_805402BC;

u8 fn_80249068(UnkPlayer* player);
void fn_8024B298(UnkPlayer* player, s32 index, Vec2f* pos);
u8 fn_8024BBB0(UnkPlayer* player);

static inline void UnkRect_copy(UnkRect* __restrict dst, const UnkRect* __restrict src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

static inline void UnkPlayer_setRect(UnkPlayer* __restrict player, s32 index, const UnkRect* __restrict rect, s32 layer,
                                     s32 id) {
    player->mRectIds[index] = id;
    player->mRectLayers[index] = layer;
    player->mRects[index].left = rect->left;
    player->mRects[index].top = rect->top;
    player->mRects[index].right = rect->right;
    player->mRects[index].bottom = rect->bottom;
}

static inline u8 UnkRect_contains(f32 x, f32 y, f32 left, f32 top, f32 right, f32 bottom) {
    u8 result = FALSE;

    if (x >= left && y >= top && x < right && y < bottom) {
        result = TRUE;
    }
    return result;
}

static inline u8 isInside(const Vec2f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    u8 result = FALSE;

    if (pos->x >= left && pos->y >= top && pos->x < right && pos->y < bottom) {
        result = TRUE;
    }
    return result;
}

u8 fn_80272C20(UnkPlayer* player, const UnkRect* rect, s32 layer, s32 id) {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    s32 i;

    if (fn_80249068(player)) {
        return 0;
    }
    if (fn_8024BBB0(player)) {
        return 0;
    }
    if (player->unk_0xCEE == 1) {
        return 0;
    }

    left = rect->left;
    top = rect->top;
    right = rect->right;
    bottom = rect->bottom;
    left -= lbl_805402BC;
    top -= lbl_805402BC;
    right += lbl_805402BC;
    bottom += lbl_805402BC;

    /* nothing to add when all of the player's points are inside */
    i = 0;
    while (TRUE) {
        Vec2f pos;
        f32 x;
        u8 inside;

        fn_8024B298(player, i, &pos);
        x = pos.x;
        inside = FALSE;
        if (x >= left && pos.y >= top && x < right && pos.y < bottom) {
            inside = TRUE;
        }
        if (!inside) {
            break;
        }
        i++;
        if (i >= 8) {
            return 0;
        }
    }

    for (i = 0; i < 80; i++) {
        if (player->mRectIds[i] < 0) {
            f32 l = rect->left;
            f32 t = rect->top;
            f32 r = rect->right;
            f32 b = rect->bottom;

            player->mRectIds[i] = id;
            player->mRectLayers[i] = layer;
            player->mRects[i].left = l;
            player->mRects[i].top = t;
            player->mRects[i].right = r;
            player->mRects[i].bottom = b;
            return 1;
        }
    }
    return 0;
}
