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
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x5DC - 0x3B8];
    /* 0x5DC */ UnkBox unk_0x5DC; // hit box
    /* 0x5EC */ u8 unk_0x5EC[0xBA4 - 0x5EC];
    /* 0xBA4 */ u8 unk_0xBA4;
} UnkPlayer;

u8 fn_802413E8(UnkPlayer* player);
u8 fn_802413F0(UnkPlayer* player);
u8 fn_80249068(UnkPlayer* player);
u8 fn_80270A8C(UnkPlayer* player);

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

/* JGeometry::TBox2<f32>::isValid */
static inline u8 UnkBox_isValid(const UnkBox* box) {
    return box->right >= box->left && box->bottom >= box->top;
}

/* JGeometry::TBox2<f32>::intersect */
static inline u8 UnkBox_intersect(UnkBox* box, const UnkBox* other) {
    if (box->left <= other->left) {
        box->left = other->left;
    }
    if (box->top <= other->top) {
        box->top = other->top;
    }
    if (box->right >= other->right) {
        box->right = other->right;
    }
    if (box->bottom >= other->bottom) {
        box->bottom = other->bottom;
    }
    return UnkBox_isValid(box);
}

u8 fn_80256C74(UnkPlayer* player, const UnkBox* box, s32 layer) {
    UnkBox hitBox;

    if (fn_80249068(player)) {
        return FALSE;
    }
    if (fn_802413E8(player)) {
        return FALSE;
    }
    if (!fn_80270A8C(player)) {
        return FALSE;
    }
    if (player->unk_0xBA4 == 0) {
        return FALSE;
    }
    if (!fn_802413F0(player)) {
        return FALSE;
    }
    if (layer != player->mLayer) {
        return FALSE;
    }
    hitBox.left = player->unk_0x5DC.left;
    hitBox.top = player->unk_0x5DC.top;
    hitBox.right = player->unk_0x5DC.right;
    hitBox.bottom = player->unk_0x5DC.bottom;
    if (UnkBox_intersect(&hitBox, box)) {
        return TRUE;
    }
    return FALSE;
}
