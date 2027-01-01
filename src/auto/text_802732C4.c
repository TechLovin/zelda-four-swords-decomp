// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0xC];
    /* 0x000C */ f32 mPosX;
    /* 0x0010 */ f32 mPosY;
    /* 0x0014 */ u8 unk_0x0014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x03B8[0x42C - 0x3B8];
    /* 0x042C */ u8 unk_0x042C;
    /* 0x042D */ u8 unk_0x042D[0x4C0 - 0x42D];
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
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
} UnkScene;

s32 fn_80240888(UnkPlayer* player);
u8 fn_80241200(UnkPlayer* player);
u8 fn_802413E8(UnkPlayer* player);
u8 fn_802413F0(UnkPlayer* player);
s32 fn_802486A0(UnkPlayer* player);
s32 fn_80248778(UnkPlayer* player);
u8 fn_80270ABC(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);

/* same body as fn_80270C88 */
static inline u8 UnkPlayer_isBusy(UnkPlayer* player) {
    if (fn_80241200(player)) {
        return TRUE;
    }
    if (fn_802486A0(player) == 4 && fn_80240888(player) != fn_80248778(player)) {
        return TRUE;
    }
    return fn_80270ABC(player);
}

static inline u8 UnkPlayer_isState33Or34(const UnkPlayer* player) {
    if (player->unk_0x1244 == 0x33 || player->unk_0x1240 == 0x33 || player->unk_0x1240 == 0x34) {
        return TRUE;
    }
    return FALSE;
}

static inline u8 UnkScene_getUnk131DF(const UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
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

u8 fn_802732C4(UnkPlayer* player, const UnkBox* box, s32 layer) {
    if (UnkPlayer_isBusy(player)) {
        return FALSE;
    }
    if (player->unk_0x042C) {
        return FALSE;
    }
    if (layer != player->mLayer) {
        return FALSE;
    }
    if (UnkPlayer_isState33Or34(player)) {
        return FALSE;
    }
    if (fn_802413E8(player)) {
        return FALSE;
    }
    if (UnkScene_getUnk131DF(fn_802D6A9C(), player->mLayer) == 0 && player->mPosY > 0.0f) {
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
