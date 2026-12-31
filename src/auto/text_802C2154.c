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

typedef struct UnkActor_802C2154 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ UnkVec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x60; // relative to mPos
    /* 0x070 */ u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x2B0 - 0x94];
    /* 0x2B0 */ u8 unk_0x2B0;
} UnkActor_802C2154;

extern const f32 lbl_80540C80; // 4.0f

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */

static inline void UnkActor_getRect(const UnkActor_802C2154* self, UnkRect* rect) {
    rect->x1 = self->unk_0x60.x1;
    rect->y1 = self->unk_0x60.y1;
    rect->x2 = self->unk_0x60.x2;
    rect->y2 = self->unk_0x60.y2;
    rect->x1 += self->mPos.x;
    rect->y1 += self->mPos.y;
    rect->x2 += self->mPos.x;
    rect->y2 += self->mPos.y;
}

/* the actor's rect, grown by margin on every side */
static inline void UnkActor_getGrownRect(const UnkActor_802C2154* self, UnkRect* rect, f32 margin) {
    rect->x1 = self->unk_0x60.x1;
    rect->y1 = self->unk_0x60.y1;
    rect->x2 = self->unk_0x60.x2;
    rect->y2 = self->unk_0x60.y2;
    rect->x1 -= margin;
    rect->y1 -= margin;
    rect->x2 += margin;
    rect->y2 += margin;
    rect->x1 += self->mPos.x;
    rect->y1 += self->mPos.y;
    rect->x2 += self->mPos.x;
    rect->y2 += self->mPos.y;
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

u8 fn_802C2154(UnkActor_802C2154* self) {
    UnkRect rect;
    s32 id;

    UnkActor_getGrownRect(self, &rect, lbl_80540C80);

    id = -1;
    while (TRUE) {
        UnkActor_802C2154* other;

        id = fn_801F78F4(fn_801F856C(), 'WARP', id);
        if (id < 0) {
            return FALSE;
        }
        other = fn_801F666C(fn_801F856C(), id);
        if (other != NULL && self->mLayer == other->mLayer && (other->unk_0x90 & 0x7F) == 4) {
            UnkRect otherRect;

            UnkActor_getRect(other, &otherRect);
            if (UnkRect_intersects(&otherRect, &rect)) {
                self->unk_0x2B0 = TRUE;
                return TRUE;
            }
        }
    }
}
