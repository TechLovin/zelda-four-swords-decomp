// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkRect {
    /* 0x0 */ f32 x1;
    /* 0x4 */ f32 y1;
    /* 0x8 */ f32 x2;
    /* 0xC */ f32 y2;
} UnkRect;

typedef struct UnkVec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2f;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0x3B4];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x458 - 0x3B8];
    /* 0x458 */ u8 unk_0x458;
    /* 0x459 */ u8 unk_0x459[0x4A0 - 0x459];
    /* 0x4A0 */ UnkRect unk_0x4A0;
    /* 0x4B0 */ UnkRect unk_0x4B0;
} UnkPlayer;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkRect unk_0xCC; // layers 0-7
    /* 0xDC */ UnkRect unk_0xDC; // layers 8 and up
} UnkScene;

extern const f32 lbl_8054029C; /* 0.5f */
extern const f32 lbl_805402B8; /* 0.25f */

UnkScene* fn_802D6A9C(void);
u8 fn_802413E8(UnkPlayer* player);
u8 fn_802413F0(UnkPlayer* player);
u8 fn_80249068(UnkPlayer* player);

static inline const UnkRect* UnkScene_getRect(const UnkScene* scene, s32 layer) {
    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

static inline void UnkRect_copy(UnkRect* rect, const UnkRect* other) {
    rect->x1 = other->x1;
    rect->y1 = other->y1;
    rect->x2 = other->x2;
    rect->y2 = other->y2;
}

static inline void UnkRect_move(UnkRect* rect, f32 x, f32 y) {
    rect->x1 += x;
    rect->y1 += y;
    rect->x2 += x;
    rect->y2 += y;
}

static inline void UnkRect_toScreen(UnkRect* rect, const UnkRect* sceneRect) {
    UnkVec2f offset;

    offset.x = -sceneRect->x1;
    offset.y = -sceneRect->y1;
    UnkRect_move(rect, offset.x, offset.y);
}

static inline f32 average4(f32 a, f32 b, f32 c, f32 d) {
    f32 sum = a + b + c + d;

    return sum * lbl_805402B8;
}

static inline u8 UnkRect_intersects(const UnkRect* a, const UnkRect* b) {
    UnkRect rect;
    u8 result;

    UnkRect_copy(&rect, a);

    if (a->x1 <= b->x1) {
        rect.x1 = b->x1;
    }
    if (a->y1 <= b->y1) {
        rect.y1 = b->y1;
    }
    if (a->x2 >= b->x2) {
        rect.x2 = b->x2;
    }
    if (a->y2 >= b->y2) {
        rect.y2 = b->y2;
    }
    result = FALSE;
    if (rect.x2 >= rect.x1 && rect.y2 >= rect.y1) {
        result = TRUE;
    }
    return result;
}

u8 fn_802738F0(UnkPlayer* player, const UnkRect* area, UnkVec2f* pos, u8 checkOuter, u8 useAverage) {
    UnkRect outer;
    UnkRect inner;
    s32 innerLayer;
    s32 outerLayer;

    if (!fn_802413F0(player)) {
        return FALSE;
    }
    if (fn_80249068(player)) {
        return FALSE;
    }
    if (fn_802413E8(player)) {
        return FALSE;
    }

    if (player->unk_0x458 == 1) {
        UnkRect_copy(&inner, &player->unk_0x4A0);
        innerLayer = player->mLayer;
        UnkRect_toScreen(&inner, UnkScene_getRect(fn_802D6A9C(), innerLayer));

        UnkRect_copy(&outer, &player->unk_0x4B0);
        outerLayer = player->mLayer;
        UnkRect_toScreen(&outer, UnkScene_getRect(fn_802D6A9C(), outerLayer));

        if (UnkRect_intersects(&inner, area)) {
            pos->x = lbl_805402B8 * (inner.x1 + inner.x2 + outer.x1 + outer.x2);
            pos->y = lbl_805402B8 * (inner.y1 + inner.y2 + outer.y1 + outer.y2);
            return TRUE;
        }
        if (checkOuter && UnkRect_intersects(&outer, area)) {
            if (useAverage) {
                pos->x = lbl_805402B8 * (inner.x1 + inner.x2 + outer.x1 + outer.x2);
                pos->y = lbl_805402B8 * (inner.y1 + inner.y2 + outer.y1 + outer.y2);
                return TRUE;
            }
            pos->x = lbl_8054029C * (outer.x1 - outer.x2) + outer.x2;
            pos->y = lbl_8054029C * (outer.y1 - outer.y2) + outer.y2;
            return TRUE;
        }
    }
    return FALSE;
}
