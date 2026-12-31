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

typedef struct UnkActor_802C2684 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ UnkVec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x60; // relative to mPos
    /* 0x070 */ u8 unk_0x70[0x1A0 - 0x70];
    /* 0x1A0 */ u32 mName;
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ union {
        s32 oblf; // 'OBLF' actors
        s16 sslf; // 'SSLF' actors
    } unk_0x230;
} UnkActor_802C2684;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkRect unk_0xCC; // layers 0-7
    /* 0xDC */ UnkRect unk_0xDC; // layers 8 and up
} UnkScene;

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

static inline void UnkRect_toScreen(UnkRect* rect, const UnkRect* sceneRect) {
    f32 x = sceneRect->x1;
    f32 y = sceneRect->y1;

    UnkRect_move(rect, -x, -y);
}

static inline void UnkActor_getRect(const UnkActor_802C2684* self, UnkRect* rect) {
    rect->x1 = self->unk_0x60.x1;
    rect->y1 = self->unk_0x60.y1;
    rect->x2 = self->unk_0x60.x2;
    rect->y2 = self->unk_0x60.y2;
    UnkRect_move(rect, self->mPos.x, self->mPos.y);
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

u8 fn_802C2684(void* self, UnkActor_802C2684* other, const UnkRect* area) {
    if (other == NULL) {
        return FALSE;
    }

    if (other->mName == 'LIFT' || other->mName == 'LIF2' || other->mName == 'CLOD' ||
        (other->mName == 'OBLF' && other->unk_0x230.oblf == 0) ||
        (other->mName == 'SSLF' && (other->unk_0x230.sslf & 0x7FFF) == 0)) {
        UnkRect rect;
        const UnkRect* sceneRect;
        s32 layer;
        f32 offsetY;
        f32 offsetX;

        UnkActor_getRect(other, &rect);
        layer = other->mLayer;
        sceneRect = UnkScene_getRect(fn_802D6A9C(), layer);
        offsetX = -sceneRect->x1;
        offsetY = -sceneRect->y1;
        UnkRect_move(&rect, offsetX, offsetY);
        if (UnkRect_intersects(&rect, area)) {
            return TRUE;
        }
    }
    return FALSE;
}
