// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec2f mPos;
    /* 0x014 */ u8 unk_0x014[0x230 - 0x14];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x32C - 0x234];
    /* 0x32C */ Vec2f unk_0x32C; /* target position */
} UnkActor;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8053EED8; // 0.5f
extern const f32 lbl_8053EEF4; // 0.0f
extern const f32 lbl_8053EF08; // 32.0f
extern const f32 lbl_8053EF0C; // 3.0f
extern const f32 lbl_8053EF10; // 8.0f
extern const f32 lbl_8053EF14; // 14.0f

#define FLT_TOLERANCE (lbl_8053EF08 * lbl_80539D44[0])

u8 fn_801CF888(UnkActor* self, const Vec2f* from, const Vec2f* to, s32 layer); /* is the way blocked? */

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EEF4) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053EED8 * guess * (lbl_8053EF0C - x * (guess * guess));
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void Vec2f_scale(Vec2f* self, f32 scale) {
    self->x *= scale;
    self->y *= scale;
}

static inline void Vec2f_negate(Vec2f* self) {
    self->x = -self->x;
    self->y = -self->y;
}

static inline void Vec2f_normalize(Vec2f* self) {
    if (!(self->x * self->x + self->y * self->y <= FLT_TOLERANCE)) {
        Vec2f_scale(self, invSqrt(self->x * self->x + self->y * self->y));
    }
}

void fn_801C9420(UnkActor* self, Vec2f* offset) {
    f32 startX = self->mPos.x;
    f32 startY = self->mPos.y;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        Vec2f prev;
        Vec2f next;
        Vec2f pos;
        f32 stepX;
        f32 stepY;

        Vec2f_normalize(offset);
        Vec2f_scale(offset, lbl_8053EF10);
        stepX = offset->x;
        stepY = offset->y;
        pos.x = startX;
        pos.y = startY;
        for (j = 0; j < 30; j++) {
            Vec2f delta;
            f32 lengthSq;

            prev.x = pos.x;
            prev.y = pos.y;
            pos.x += stepX;
            pos.y += stepY;
            if (fn_801CF888(self, &prev, &pos, self->mLayer)) {
                break;
            }
            Vec2f_set(&delta, self->unk_0x32C.x - pos.x, self->unk_0x32C.y - pos.y);
            lengthSq = delta.x * delta.x + delta.y * delta.y;
            if (!(lengthSq <= FLT_TOLERANCE)) {
                Vec2f_scale(&delta, invSqrt(lengthSq));
            }
            Vec2f_scale(&delta, lbl_8053EF14);
            next.x = pos.x + delta.x;
            next.y = pos.y + delta.y;
            if (!fn_801CF888(self, &pos, &next, self->mLayer)) {
                Vec2f_set(offset, pos.x - startX, pos.y - startY);
                return;
            }
        }
        Vec2f_negate(offset);
    }
    self->mFlags |= 0x100000;
    Vec2f_negate(offset);
    Vec2f_normalize(offset);
    Vec2f_scale(offset, lbl_8053EF10);
}
