// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
    /* 0x0000 */ u8 unk_0x000[0x10];
    /* 0x0010 */ f32 unk_0x010;
    /* 0x0014 */ u8 unk_0x014[0x3B4 - 0x14];
    /* 0x03B4 */ s32 mLayer;
    /* 0x03B8 */ u8 unk_0x3B8[0x4D0 - 0x3B8];
    /* 0x04D0 */ UnkRect unk_0x4D0;
    /* 0x04E0 */ u8 unk_0x4E0[0xCFC - 0x4E0];
    /* 0x0CFC */ u8 unk_0xCFC;
    /* 0x0CFD */ u8 unk_0xCFD[0x1240 - 0xCFD];
    /* 0x1240 */ s32 unk_0x1240; /* state */
    /* 0x1244 */ s32 unk_0x1244; /* requested state */
} UnkPlayer;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkRect unk_0xCC; // layers 0-7
    /* 0xDC */ UnkRect unk_0xDC; // layers 8 and up
} UnkScene;

extern const f32 lbl_8054028C; /* 0.0f */

UnkScene* fn_802D6A9C(void);
u8 fn_802413F0(UnkPlayer* player);
s32 fn_80241864(UnkPlayer* player);
u8 fn_80251BFC(UnkPlayer* player, s32 state);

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

static inline u8 UnkRect_intersects(const UnkRect* a, const UnkRect* b) {
    u8 result;
    f32 y2;
    f32 x2;
    f32 y1;
    f32 x1;

    x1 = a->x1;
    y1 = a->y1;
    x2 = a->x2;
    y2 = a->y2;

    if (x1 <= b->x1) {
        x1 = b->x1;
    }
    if (y1 <= b->y1) {
        y1 = b->y1;
    }
    if (x2 >= b->x2) {
        x2 = b->x2;
    }
    if (y2 >= b->y2) {
        y2 = b->y2;
    }
    result = FALSE;
    if (x2 >= x1 && y2 >= y1) {
        result = TRUE;
    }
    return result;
}

static inline u8 isState33Or34(UnkPlayer* player) {
    if (player->unk_0x1244 == 0x33 || player->unk_0x1240 == 0x33 || player->unk_0x1240 == 0x34) {
        return TRUE;
    }
    return FALSE;
}

// same check as fn_80270A04
static inline u8 isUnkCFCReady(UnkPlayer* player) {
    u8 result = FALSE;

    if (fn_80241864(player) <= 0 && player->unk_0xCFC != 0) {
        result = TRUE;
    }
    return result;
}

u8 fn_802724E0(UnkPlayer* player, const UnkRect* area, s32 layer) {
    UnkRect areaRect;
    UnkRect playerRect;
    s32 playerLayer;

    if (!fn_802413F0(player)) {
        return FALSE;
    }
    if (layer != player->mLayer && (player->mLayer >= 8 || layer != 8)) {
        return FALSE;
    }
    if (player->unk_0x010 > lbl_8054028C) {
        return FALSE;
    }
    if (!(isState33Or34(player) && isUnkCFCReady(player)) && !fn_80251BFC(player, 0x19)) {
        return FALSE;
    }

    UnkRect_copy(&areaRect, area);
    UnkRect_toScreen(&areaRect, UnkScene_getRect(fn_802D6A9C(), layer));

    UnkRect_copy(&playerRect, &player->unk_0x4D0);
    playerLayer = player->mLayer;
    UnkRect_toScreen(&playerRect, UnkScene_getRect(fn_802D6A9C(), playerLayer));

    return UnkRect_intersects(&playerRect, &areaRect);
}
