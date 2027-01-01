// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC; /* layers 0-7 */
    /* 0xDC */ UnkBox unk_0xDC; /* layers 8 and up */
} UnkScene;

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ u8 (*unk_0x4C)(UnkActor* self, s32 layer, const Vec3f* pos); /* is the position blocked? */
} UnkActorVtable;

struct UnkActor {
    /* 0x0 */ UnkActorVtable* vtable;
};

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8053EFC4; // 0.0f
extern const f32 lbl_8053EFDC; // 8.0f
extern const f32 lbl_8053EFE0; // 32.0f
extern const f32 lbl_8053EFE4; // 0.5f
extern const f32 lbl_8053EFE8; // 3.0f
extern const f32 lbl_8053EFF8; // 0.125f

UnkScene* fn_802D6A9C(void);

static inline UnkBox* getBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    }
    return &scene->unk_0xDC;
}

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 fastSqrt(f32 x) {
    if (x > lbl_8053EFC4) {
        f32 guess = __frsqrte(x);
        return guess * x;
    }
    return x;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EFC4) {
        return x;
    }
    guess = __frsqrte(x);
    x = lbl_8053EFE4 * guess * (lbl_8053EFE8 - x * (guess * guess));
    return x;
}

u8 fn_801CFA70(UnkActor* self, const Vec2f* from, const Vec2f* to, s32 layer) {
    UnkBox* box = getBox(layer);
    Vec3f pos;
    Vec2f delta;
    f32 lengthSq;
    f32 distance;
    s32 count;
    s32 i;
    u8 blocked;

    if (from->x < box->left || from->y < box->top || from->x >= box->right || from->y >= box->bottom ||
        to->x < box->left || to->y < box->top || to->x >= box->right || to->y >= box->bottom) {
        return TRUE;
    }

    delta.y = to->y - from->y;
    delta.x = to->x - from->x;
    lengthSq = lengthSquared(delta.x, delta.y);
    distance = fastSqrt(lengthSq);
    if (distance <= lbl_8053EFC4) {
        Vec3f start;

        start.x = from->x;
        start.y = from->y;
        start.z = lbl_8053EFC4;
        return self->vtable->unk_0x4C(self, layer, &start);
    }

    blocked = FALSE;
    if (!(lengthSq <= lbl_8053EFE0 * lbl_80539D44[0])) {
        lengthSq = invSqrt(lengthSq);
        delta.x *= lengthSq;
        delta.y *= lengthSq;
    }
    delta.x *= lbl_8053EFDC;
    delta.y *= lbl_8053EFDC;
    pos.x = from->x;
    pos.y = from->y;
    pos.z = lbl_8053EFC4;
    count = (s32)(lbl_8053EFF8 * distance) + 1;
    for (i = 0; i < count; i++) {
        if (self->vtable->unk_0x4C(self, layer, &pos)) {
            blocked = TRUE;
            break;
        }
        pos.x += delta.x;
        pos.y += delta.y;
    }
    if (!blocked) {
        Vec3f end;

        end.x = to->x;
        end.y = to->y;
        end.z = lbl_8053EFC4;
        blocked = self->vtable->unk_0x4C(self, layer, &end);
    }
    return blocked;
}
