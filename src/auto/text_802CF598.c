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

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_802CF598 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
} UnkActor_802CF598;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkRect unk_0xCC; /* layers 0-7 */
    /* 0xDC */ UnkRect unk_0xDC; /* layers 8 and up */
} UnkScene;

extern const f32 lbl_80540E58;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor_802CF598* actor, u32 soundId, s32 arg2);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
void* fn_801F856C(void); /* actor manager */
UnkScene* fn_802D6A9C(void);

static inline const UnkRect* UnkScene_getRect(const UnkScene* scene, s32 layer) {
    return layer < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;
}

static inline void UnkRect_move(UnkRect* rect, f32 x, f32 y) {
    rect->x1 += x;
    rect->y1 += y;
    rect->x2 += x;
    rect->y2 += y;
}

static inline void UnkRect_toScreen(UnkRect* rect, s32 layer) {
    const UnkRect* sceneRect = UnkScene_getRect(fn_802D6A9C(), layer);
    Vec2f offset;

    offset.x = -sceneRect->x1;
    offset.y = -sceneRect->y1;
    UnkRect_move(rect, offset.x, offset.y);
}

static inline void UnkActor_getRect(const UnkActor_802CF598* self, UnkRect* rect) {
    rect->x1 = self->unk_0x060.x1;
    rect->y1 = self->unk_0x060.y1;
    rect->x2 = self->unk_0x060.x2;
    rect->y2 = self->unk_0x060.y2;
    UnkRect_move(rect, self->mPos.x, self->mPos.y);
}

static inline void UnkActor_getScreenRect(const UnkActor_802CF598* self, UnkRect* rect) {
    UnkActor_getRect(self, rect);
    UnkRect_toScreen(rect, self->mLayer);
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

/* steps id to the next actor with that name and returns it, -1 if there is none */
static inline s32 stepActorId(u32 name, s32* id) {
    *id = fn_801F78F4(fn_801F856C(), name, *id);
    return *id;
}

/* steps id to the next actor with that name, FALSE if there is none */
static inline BOOL nextActorId(u32 name, s32* id) {
    s32 nextId = fn_801F78F4(fn_801F856C(), name, *id);
    *id = nextId;
    return nextId >= 0;
}

u8 fn_802CF598(UnkActor_802CF598* self) {
    UnkRect rect;
    s32 id = -1;

    UnkActor_getScreenRect(self, &rect);

    while (TRUE) {
        UnkActor_802CF598* other;
        s32 nextId = fn_801F78F4(fn_801F856C(), 'BLZ2', id);

        id = nextId;
        if (nextId < 0) {
            return FALSE;
        }
        if (nextId == self->mId) {
            continue;
        }
        other = fn_801F666C(fn_801F856C(), nextId);
        if (other != NULL) {
            UnkRect otherRect;

            UnkActor_getScreenRect(other, &otherRect);
            if (UnkRect_intersects(&otherRect, &rect)) {
                fn_801F0E34(self, 0x3002F, 0);
                fn_8013CC50(self->mLayer, &self->mPos, 0x1A2, 1, 0, NULL, NULL, 1, lbl_80540E58);
                return TRUE;
            }
        }
    }
}
