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

typedef struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f;

typedef struct UnkActor_802BACE4 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ UnkVec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x60; // relative to mPos
    /* 0x070 */ u8 unk_0x70[0x264 - 0x70];
    /* 0x264 */ s32 unk_0x264;
} UnkActor_802BACE4;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */

static inline void UnkRect_move(UnkRect* self, f32 x, f32 y) {
    self->x1 += x;
    self->y1 += y;
    self->x2 += x;
    self->y2 += y;
}

static inline void UnkActor_getRect(const UnkActor_802BACE4* self, UnkRect* rect) {
    rect->x1 = self->unk_0x60.x1 + self->mPos.x;
    rect->y1 = self->unk_0x60.y1 + self->mPos.y;
    rect->x2 = self->unk_0x60.x2 + self->mPos.x;
    rect->y2 = self->unk_0x60.y2 + self->mPos.y;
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

u8 fn_802BACE4(UnkActor_802BACE4* self) {
    UnkRect rect;
    s32 id;

    if (self->unk_0x264 != 0) {
        return FALSE;
    }
    rect.x1 = self->unk_0x60.x1;
    rect.y1 = self->unk_0x60.y1;
    rect.x2 = self->unk_0x60.x2;
    rect.y2 = self->unk_0x60.y2;
    UnkRect_move(&rect, self->mPos.x, self->mPos.y);

    id = -1;
    while (TRUE) {
        UnkActor_802BACE4* other;

        id = fn_801F78F4(fn_801F856C(), 'ICEB', id);
        if (id < 0) {
            return FALSE;
        }
        other = fn_801F666C(fn_801F856C(), id);
        if (other != NULL && self->mLayer == other->mLayer) {
            UnkRect otherRect;

            otherRect.x1 = other->unk_0x60.x1;
            otherRect.y1 = other->unk_0x60.y1;
            otherRect.x2 = other->unk_0x60.x2;
            otherRect.y2 = other->unk_0x60.y2;
            UnkRect_move(&otherRect, other->mPos.x, other->mPos.y);
            if (UnkRect_intersects(&otherRect, &rect)) {
                return TRUE;
            }
        }
    }
}
