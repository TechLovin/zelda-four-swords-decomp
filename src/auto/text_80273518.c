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
    /* 0x000 */ u8 unk_0x000[0x2F4];
    /* 0x2F4 */ UnkVec2f unk_0x2F4; // position
    /* 0x2FC */ u8 unk_0x2FC[0x3B4 - 0x2FC];
    /* 0x3B4 */ s32 mLayer;
    /* 0x3B8 */ u8 unk_0x3B8[0x459 - 0x3B8];
    /* 0x459 */ u8 unk_0x459;
    /* 0x45A */ u8 unk_0x45A[0xD68 - 0x45A];
    /* 0xD68 */ s32 unk_0xD68; // actor id
} UnkPlayer;

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0x48];
    /* 0x48 */ void (*unkVirtual_0x48)(UnkActor* self);
} UnkActorVtable;

struct UnkActor {
    /* 0x00 */ UnkActorVtable* vtable;
    /* 0x04 */ u8 unk_0x04[0x60 - 0x4];
    /* 0x60 */ UnkRect unk_0x60; // hit box
};

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkRect unk_0xCC; // layers 0-7
    /* 0xDC */ UnkRect unk_0xDC; // layers 8 and up
} UnkScene;

extern const f32 lbl_8054029C; /* 0.5f */
extern const f32 lbl_805402C0; /* -8.0f */
extern const f32 lbl_805402C4; /* 8.0f */

void* fn_801F856C(void); /* actor manager */
UnkActor* fn_801F666C(void* manager, s32 id);
u8 fn_802413E8(UnkPlayer* player);
u8 fn_802413F0(UnkPlayer* player);
u8 fn_80249068(UnkPlayer* player);
u8 fn_8025F590(UnkPlayer* player);
UnkScene* fn_802D6A9C(void);

static inline const UnkRect* UnkScene_getRect(const UnkScene* scene, s32 layer) {
    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

static inline void UnkRect_set(UnkRect* rect, f32 x1, f32 y1, f32 x2, f32 y2) {
    rect->x1 = x1;
    rect->y1 = y1;
    rect->x2 = x2;
    rect->y2 = y2;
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

static inline void UnkRect_moveBy(UnkRect* rect, const UnkVec2f* offset) {
    rect->x1 += offset->x;
    rect->y1 += offset->y;
    rect->x2 += offset->x;
    rect->y2 += offset->y;
}

static inline void UnkRect_toLayerScreen(UnkRect* rect, s32 layer) {
    const UnkRect* sceneRect = UnkScene_getRect(fn_802D6A9C(), layer);
    UnkVec2f offset;

    offset.x = -sceneRect->x1;
    offset.y = -sceneRect->y1;
    UnkRect_moveBy(rect, &offset);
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

u8 fn_80273518(UnkPlayer* player, const UnkRect* area, s32 layer, UnkVec2f* pos) {
    UnkRect rect;
    UnkRect actorRect;
    UnkRect areaRect;
    UnkActor* actor;
    s32 actorLayer;
    s32 playerLayer;

    if (!fn_802413F0(player)) {
        return FALSE;
    }
    if (fn_80249068(player)) {
        return FALSE;
    }
    if (fn_802413E8(player)) {
        return FALSE;
    }
    if (layer != player->mLayer) {
        return FALSE;
    }

    UnkRect_copy(&areaRect, area);
    UnkRect_toScreen(&areaRect, UnkScene_getRect(fn_802D6A9C(), layer));

    if (layer != player->mLayer && (player->mLayer != 8 || layer >= 8)) {
        return FALSE;
    }

    if (player->unk_0x459) {
        if (fn_8025F590(player)) {
            UnkRect_set(&rect, -8.0f, -8.0f, 8.0f, 8.0f);
            playerLayer = player->mLayer;
            UnkRect_toScreen(&rect, UnkScene_getRect(fn_802D6A9C(), playerLayer));
            UnkRect_move(&rect, player->unk_0x2F4.x, player->unk_0x2F4.y);

            if (UnkRect_intersects(&rect, &areaRect)) {
                pos->x = lbl_8054029C * (rect.x1 - rect.x2) + rect.x2;
                pos->y = lbl_8054029C * (rect.y1 - rect.y2) + rect.y2;
                return TRUE;
            }
        } else {
            actor = fn_801F666C(fn_801F856C(), player->unk_0xD68);
            if (actor != NULL) {
                UnkRect_copy(&actorRect, &actor->unk_0x60);
                actorLayer = player->mLayer;
                UnkRect_toScreen(&actorRect, UnkScene_getRect(fn_802D6A9C(), actorLayer));
                UnkRect_move(&actorRect, player->unk_0x2F4.x, player->unk_0x2F4.y);

                if (UnkRect_intersects(&actorRect, &areaRect)) {
                    pos->x = lbl_8054029C * (actorRect.x1 - actorRect.x2) + actorRect.x2;
                    pos->y = lbl_8054029C * (actorRect.y1 - actorRect.y2) + actorRect.y2;
                    actor->vtable->unkVirtual_0x48(actor);
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}
