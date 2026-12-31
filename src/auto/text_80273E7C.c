// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
} UnkScene;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 mLayer;
} UnkPlayer;

u8 fn_802413F0(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);
u8 fn_802738F0(UnkPlayer* player, UnkBox* box, Vec2f* pos, s32 arg3, s32 arg4);

static inline UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();
    if (layer < 8) {
        return &scene->unk_0xCC;
    } else {
        return &scene->unk_0xDC;
    }
}

static inline void UnkBox_copy(UnkBox* dst, const UnkBox* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

static inline void UnkBox_move(UnkBox* box, f32 x, f32 y) {
    box->left += x;
    box->top += y;
    box->right += x;
    box->bottom += y;
}

u8 fn_80273E7C(UnkPlayer* player, UnkBox* box, s32 layer, Vec2f* pos, s32 arg4) {
    UnkBox local;
    UnkBox* layerBox;
    u8 result;

    if (!fn_802413F0(player)) {
        return FALSE;
    }
    if (layer != player->mLayer) {
        return FALSE;
    }

    UnkBox_set(&local, box->left, box->top, box->right, box->bottom);
    layerBox = getLayerBox(layer);
    UnkBox_move(&local, -layerBox->left, -layerBox->top);

    result = fn_802738F0(player, &local, pos, arg4, 0);
    if (result == TRUE) {
        layerBox = getLayerBox(layer);
        pos->x += layerBox->left;
        pos->y += layerBox->top;
    }
    return result;
}
