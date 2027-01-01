// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ Vec3f mPos;
    /* 0x014 */ u8 unk_0x014[0x3B4 - 0x14];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x3EC - 0x3B8];
    /* 0x3EC */ s32 mDirection;
    /* 0x3F0 */ u8 unk_0x3F0[0x3F4 - 0x3F0];
    /* 0x3F4 */ s32 unk_0x3F4; // timer
    /* 0x3F8 */ u8 unk_0x3F8[0x5EC - 0x3F8];
    /* 0x5EC */ UnkBox unk_0x5EC;
    /* 0x5FC */ u8 unk_0x5FC[0xB98 - 0x5FC];
    /* 0xB98 */ u8 unk_0xB98;
} UnkPlayer;

extern const f32 lbl_80540288;
extern const f32 lbl_8054028C;
extern const f32 lbl_8054029C; /* 0.5f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_80240808(UnkPlayer* player); // has a leader
u8 fn_80241200(UnkPlayer* player);
u8 fn_802413F0(UnkPlayer* player);
s32 fn_802486A0(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 arg1);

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

u8 fn_80272224(UnkPlayer* player, const UnkBox* box, s32 layer, s32 direction, u8 playEffect, u8 playSound) {
    if (!fn_802413F0(player)) {
        return FALSE;
    }
    if (layer != player->mLayer) {
        return FALSE;
    }
    if (player->mPos.z > lbl_8054028C) {
        return FALSE;
    }
    if (player->unk_0xB98 == 0) {
        return FALSE;
    }
    if (fn_80240808(player) && fn_802486A0(player) == 5) {
        return FALSE;
    }
    if (fn_80241200(player)) {
        return FALSE;
    }
    if (direction < 0) {
        return FALSE;
    }

    // the player has to face the opposite direction
    if (player->mDirection >= 0 && direction >= 0) {
        switch (player->mDirection) {
            case 0:
                if (direction != 1) {
                    return FALSE;
                }
                break;
            case 1:
                if (direction != 0) {
                    return FALSE;
                }
                break;
            case 2:
                if (direction != 3) {
                    return FALSE;
                }
                break;
            case 3:
                if (direction != 2) {
                    return FALSE;
                }
                break;
        }
    }

    if (UnkBox_intersects(&player->unk_0x5EC, box)) {
        if (playEffect == TRUE && player->unk_0x3F4 <= 0) {
            Vec3f pos;
            pos.x = lbl_8054029C * (player->unk_0x5EC.left - player->unk_0x5EC.right) + player->unk_0x5EC.right;
            pos.y = lbl_8054029C * (player->unk_0x5EC.top - player->unk_0x5EC.bottom) + player->unk_0x5EC.bottom;
            pos.z = player->mPos.z;
            fn_8013CC50(player->mLayer, &pos, 0x117, 1, 1, NULL, NULL, 1, lbl_80540288);
            fn_8013CC50(player->mLayer, &pos, 0x118, 1, 1, NULL, NULL, 1, lbl_80540288);
        }
        if (playSound == TRUE && player->unk_0x3F4 <= 0) {
            fn_8024F0E8(player, 0x20003);
        }
        player->unk_0x3F4 = 5;
        return TRUE;
    }
    return FALSE;
}
