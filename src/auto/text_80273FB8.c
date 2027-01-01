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
} UnkBox; // size 0x10

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ f32 mPosX;
    /* 0x000C */ f32 mPosY;
    /* 0x0010 */ f32 mPosZ;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x492 - 0x3B8];
    /* 0x0492 */ u8 unk_0x0492;
    /* 0x0493 */ u8 unk_0x0493[0x4C0 - 0x493];
    /* 0x04C0 */ UnkBox unk_0x04C0;
    /* 0x04D0 */ u8 unk_0x04D0[0xCEE - 0x4D0];
    /* 0x0CEE */ u8 unk_0x0CEE;
    /* 0x0CEF */ u8 unk_0x0CEF;
    /* 0x0CF0 */ u8 unk_0x0CF0;
    /* 0x0CF1 */ u8 unk_0x0CF1[0x1215 - 0xCF1];
    /* 0x1215 */ u8 unk_0x1215;
    /* 0x1216 */ u8 unk_0x1216;
    /* 0x1217 */ u8 unk_0x1217[0x1238 - 0x1217];
    /* 0x1238 */ s32 unk_0x1238;
    /* 0x123C */ u8 unk_0x123C[0x1240 - 0x123C];
    /* 0x1240 */ s32 unk_0x1240;
    /* 0x1244 */ s32 unk_0x1244;
} UnkPlayer;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0xCC];
    /* 0x000CC */ UnkBox unk_0xCC; // layers 0-7
    /* 0x000DC */ UnkBox unk_0xDC; // layers 8 and up
    /* 0x000EC */ u8 unk_0xEC[0x131DF - 0xEC];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

extern const f32 lbl_805402C4; // 8.0f

u8 fn_802413E8(UnkPlayer* player);
u8 fn_802413F0(UnkPlayer* player);
s32 fn_80247BD4(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);

static inline u8 UnkPlayer_isState33Or34(const UnkPlayer* player) {
    if (player->unk_0x1244 == 0x33 || player->unk_0x1240 == 0x33 || player->unk_0x1240 == 0x34) {
        return TRUE;
    }
    return FALSE;
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();
    if (layer < 8) {
        return &scene->unk_0xCC;
    } else {
        return &scene->unk_0xDC;
    }
}

static inline u8 UnkBox_intersects(const UnkBox* a, const UnkBox* b) {
    UnkBox box;
    u8 result;

    box.left = a->left;
    box.top = a->top;
    box.right = a->right;
    box.bottom = a->bottom;

    if (box.left <= b->left) {
        box.left = b->left;
    }
    if (box.top <= b->top) {
        box.top = b->top;
    }
    if (box.right >= b->right) {
        box.right = b->right;
    }
    if (box.bottom >= b->bottom) {
        box.bottom = b->bottom;
    }
    result = FALSE;
    if (box.right >= box.left && box.bottom >= box.top) {
        result = TRUE;
    }
    return result;
}

/* same tests as fn_802730D8 */
static inline u8 UnkPlayer_isTouchingBox(UnkPlayer* player, const UnkBox* box, s32 layer) {
    if (layer != player->mLayer) {
        return FALSE;
    }
    if (UnkPlayer_isState33Or34(player)) {
        return FALSE;
    }
    if (fn_802413E8(player)) {
        return FALSE;
    }
    if (UnkScene_getUnk131DF(fn_802D6A9C(), player->mLayer) == 0 && player->mPosZ > lbl_805402C4) {
        return FALSE;
    }
    if (player->unk_0x0CEE) {
        return FALSE;
    }
    if (player->unk_0x1216) {
        return FALSE;
    }
    if (player->unk_0x1215) {
        return FALSE;
    }
    if (player->unk_0x0CF0) {
        return FALSE;
    }
    if (player->unk_0x1238 > 0) {
        return FALSE;
    }
    if (!fn_802413F0(player)) {
        return FALSE;
    }
    return UnkBox_intersects(&player->unk_0x04C0, box);
}

s32 fn_80273FB8(UnkPlayer* player, const UnkBox* box, s32 layer, Vec2f* pos) {
    u8 result;

    player->unk_0x0492 = 0;
    if (!fn_802413F0(player)) {
        return FALSE;
    }
    if (layer != player->mLayer) {
        return FALSE;
    }
    result = FALSE;
    if (fn_80247BD4(player) > 0) {
        result = UnkPlayer_isTouchingBox(player, box, layer);
        if (result == TRUE) {
            pos->x = player->mPosX;
            pos->y = player->mPosY;
        }
        player->unk_0x0492 = 1;
    }
    if (result == TRUE) {
        UnkBox* layerBox = getLayerBox(layer);
        pos->x += layerBox->left;
        pos->y += layerBox->top;
    }
    return result;
}
