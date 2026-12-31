// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x5CC - 0x3B8];
    /* 0x5CC */ UnkBox unk_0x5CC;
    /* 0x5DC */ u8 unk_0x5DC[0xB9E - 0x5DC];
    /* 0xB9E */ u8 unk_0xB9E;
} UnkPlayer;

extern const f32 lbl_805400C0; /* 0.5f */

u8 fn_802413E8(UnkPlayer* player);
u8 fn_802413F0(UnkPlayer* player);
u8 fn_80249068(UnkPlayer* player);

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

u8 fn_80256DCC(UnkPlayer* player, const UnkBox* box, s32 layer, Vec2f* outPos) {
    if (fn_80249068(player)) {
        return FALSE;
    }
    if (fn_802413E8(player)) {
        return FALSE;
    }
    if (player->unk_0xB9E == 0) {
        return FALSE;
    }
    if (!fn_802413F0(player)) {
        return FALSE;
    }
    if (layer != player->mLayer) {
        return FALSE;
    }
    if (UnkBox_intersects(&player->unk_0x5CC, box)) {
        outPos->x = lbl_805400C0 * (player->unk_0x5CC.left - player->unk_0x5CC.right) + player->unk_0x5CC.right;
        outPos->y = lbl_805400C0 * (player->unk_0x5CC.top - player->unk_0x5CC.bottom) + player->unk_0x5CC.bottom;
        return TRUE;
    }
    return FALSE;
}
