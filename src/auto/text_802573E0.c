/* Functions from 0x802573E0 to 0x802577E0, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} Rect;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x0[0x4E0];
    /* 0x4E0 */ Rect unk_0x4E0[3];
    /* 0x510 */ Rect unk_0x510[3];
    /* 0x540 */ Rect unk_0x540;
    /* 0x550 */ u8 unk_0x550[0x590 - 0x550];
    /* 0x590 */ Rect unk_0x590;
    /* 0x5A0 */ u8 unk_0x5A0[0xB00 - 0x5A0];
    /* 0xB00 */ s32 unk_0xB00[3]; /* actor ids, indexed by unk_0xB7C */
    /* 0xB0C */ s32 unk_0xB0C[3]; /* actor ids, indexed by unk_0xB80 */
    /* 0xB18 */ s32 unk_0xB18;
    /* 0xB1C */ u8 unk_0xB1C[0xB38 - 0xB1C];
    /* 0xB38 */ s32 unk_0xB38;
    /* 0xB3C */ u8 unk_0xB3C[0xB40 - 0xB3C];
    /* 0xB40 */ s32 unk_0xB40[3];
    /* 0xB4C */ s32 unk_0xB4C[3];
    /* 0xB58 */ s32 unk_0xB58;
    /* 0xB5C */ u8 unk_0xB5C[0xB6C - 0xB5C];
    /* 0xB6C */ s32 unk_0xB6C;
    /* 0xB70 */ u8 unk_0xB70[0xB7C - 0xB70];
    /* 0xB7C */ s32 unk_0xB7C;
    /* 0xB80 */ s32 unk_0xB80;
} UnkPlayer;

extern const f32 lbl_805400C0; /* 0.5f */

static inline u8 Rect_Intersects(const Rect* a, const Rect* b) {
    Rect rect;
    u8 result;

    rect.left = a->left;
    rect.top = a->top;
    rect.right = a->right;
    rect.bottom = a->bottom;

    if (rect.left <= b->left) {
        rect.left = b->left;
    }
    if (rect.top <= b->top) {
        rect.top = b->top;
    }
    if (rect.right >= b->right) {
        rect.right = b->right;
    }
    if (rect.bottom >= b->bottom) {
        rect.bottom = b->bottom;
    }
    result = FALSE;
    if (rect.right >= rect.left && rect.bottom >= rect.top) {
        result = TRUE;
    }
    return result;
}

u8 fn_802573E0(UnkPlayer* player, const Rect* rect, s32 arg2, Vec2f* outPos) {
    if (player->unk_0xB38 < 0) {
        return 0;
    }
    if (player->unk_0xB6C != arg2) {
        return 0;
    }
    if (Rect_Intersects(&player->unk_0x590, rect)) {
        outPos->x = lbl_805400C0 * (player->unk_0x590.left - player->unk_0x590.right) + player->unk_0x590.right;
        outPos->y = lbl_805400C0 * (player->unk_0x590.top - player->unk_0x590.bottom) + player->unk_0x590.bottom;
        return 1;
    }
    return 0;
}

u8 fn_802574CC(UnkPlayer* player, const Rect* rect, s32 arg2, Vec2f* outPos) {
    if (player->unk_0xB18 < 0) {
        return 0;
    }
    if (player->unk_0xB58 != arg2) {
        return 0;
    }
    if (Rect_Intersects(&player->unk_0x540, rect)) {
        outPos->x = lbl_805400C0 * (player->unk_0x540.left - player->unk_0x540.right) + player->unk_0x540.right;
        outPos->y = lbl_805400C0 * (player->unk_0x540.top - player->unk_0x540.bottom) + player->unk_0x540.bottom;
        return 1;
    }
    return 0;
}

u8 fn_802575B8(UnkPlayer* player, const Rect* rect, s32 arg2, Vec2f* outPos) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (player->unk_0xB0C[i] >= 0 && player->unk_0xB4C[i] == arg2 && Rect_Intersects(&player->unk_0x510[i], rect)) {
            outPos->x = lbl_805400C0 * (player->unk_0x510[i].left - player->unk_0x510[i].right) + player->unk_0x510[i].right;
            outPos->y = lbl_805400C0 * (player->unk_0x510[i].top - player->unk_0x510[i].bottom) + player->unk_0x510[i].bottom;
            player->unk_0xB80 = i;
            return 1;
        }
    }
    player->unk_0xB80 = -1;
    return 0;
}

u8 fn_802576CC(UnkPlayer* player, const Rect* rect, s32 arg2, Vec2f* outPos) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (player->unk_0xB00[i] >= 0 && player->unk_0xB40[i] == arg2 && Rect_Intersects(&player->unk_0x4E0[i], rect)) {
            outPos->x = lbl_805400C0 * (player->unk_0x4E0[i].left - player->unk_0x4E0[i].right) + player->unk_0x4E0[i].right;
            outPos->y = lbl_805400C0 * (player->unk_0x4E0[i].top - player->unk_0x4E0[i].bottom) + player->unk_0x4E0[i].bottom;
            player->unk_0xB7C = i;
            return 1;
        }
    }
    player->unk_0xB7C = -1;
    return 0;
}

