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

static inline u8 UnkRect_intersects(const UnkRect* a, const UnkRect* b) {
    UnkRect rect;
    u8 result;

    rect.x1 = a->x1;
    rect.y1 = a->y1;
    rect.x2 = a->x2;
    rect.y2 = a->y2;

    if (rect.x1 <= b->x1) {
        rect.x1 = b->x1;
    }
    if (rect.y1 <= b->y1) {
        rect.y1 = b->y1;
    }
    if (rect.x2 >= b->x2) {
        rect.x2 = b->x2;
    }
    if (rect.y2 >= b->y2) {
        rect.y2 = b->y2;
    }
    result = FALSE;
    if (rect.x2 >= rect.x1 && rect.y2 >= rect.y1) {
        result = TRUE;
    }
    return result;
}
