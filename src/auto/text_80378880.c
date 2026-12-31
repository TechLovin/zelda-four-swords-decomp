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

typedef struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f;

typedef struct UnkActor_80378880 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ UnkVec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x60; // relative to mPos
} UnkActor_80378880;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
s32 fn_802BA9F0(void* actor);                         /* the 'FIRE' actor's index */
s32 fn_802BA9F8(void* actor);                         /* the 'FIRE' actor's state */

static inline void UnkRect_move(UnkRect* rect, f32 x, f32 y) {
    rect->x1 += x;
    rect->y1 += y;
    rect->x2 += x;
    rect->y2 += y;
}

static inline void UnkActor_getRect(const UnkActor_80378880* self, UnkRect* rect) {
    rect->x1 = self->unk_0x60.x1;
    rect->y1 = self->unk_0x60.y1;
    rect->x2 = self->unk_0x60.x2;
    rect->y2 = self->unk_0x60.y2;
    UnkRect_move(rect, self->mPos.x, self->mPos.y);
}

static inline u8 UnkRect_intersects(const UnkRect* a, const UnkRect* b) {
    u8 result;
    f32 x2;
    f32 y1;
    f32 x1;
    f32 y2;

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

u8 fn_80378880(UnkActor_80378880* self) {
    UnkRect rect;
    s32 id;
    u8 litFires;

    UnkActor_getRect(self, &rect);

    id = -1;
    litFires = 0;
    while (TRUE) {
        UnkActor_80378880* other;

        id = fn_801F78F4(fn_801F856C(), 'FIRE', id);
        if (id < 0) {
            break;
        }
        other = fn_801F666C(fn_801F856C(), id);
        if (other != NULL && self->mLayer == other->mLayer) {
            UnkRect otherRect;

            UnkActor_getRect(other, &otherRect);
            if (UnkRect_intersects(&otherRect, &rect) && fn_802BA9F8(other) == 1) {
                litFires |= 1 << fn_802BA9F0(other);
            }
        }
    }
    return litFires == 0xF;
}
