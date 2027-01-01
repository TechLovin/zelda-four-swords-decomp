// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkActor UnkActor;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80539D44[];         // __float_epsilon
extern const f32 lbl_8053EFC4;     // 0.0f
extern const f32 lbl_8053EFE0;     // 32.0f
extern const f32 lbl_8053EFE4;     // 0.5f
extern const f32 lbl_8053EFE8;     // 3.0f
extern f32 lbl_8053EFF4;           // 7.0f

#define FLT_TOLERANCE (lbl_8053EFE0 * lbl_80539D44[0])

u8 fn_801CFA70(UnkActor* self, const Vec2f* from, const Vec2f* to, s32 layer);

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline BOOL isZero(f32 x, f32 y) {
    return lengthSquared(x, y) <= FLT_TOLERANCE;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EFC4) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053EFE4 * guess * (lbl_8053EFE8 - x * (guess * guess));
}

/* Is the way blocked, on the line itself or on the parallel lines at either side of it? */
u8 fn_801CF888(UnkActor* self, const Vec2f* from, const Vec2f* to, s32 layer) {
    u8 blocked = fn_801CFA70(self, from, to, layer);

    if (!blocked) {
        Vec2f delta;
        BOOL zero;

        delta.y = to->y - from->y;
        delta.x = to->x - from->x;
        zero = isZero(delta.x, delta.y);
        if (!zero) {
            Vec2f start;
            Vec2f end;
            f32 cos;
            f32 sin;
            f32 offsetX;
            f32 offsetY;
            const f32 width = lbl_8053EFF4;
            f32 lengthSq = lengthSquared(delta.x, delta.y);

            if (!(lengthSq <= FLT_TOLERANCE)) {
                lengthSq = invSqrt(lengthSq);
                delta.x *= lengthSq;
                delta.y *= lengthSq;
            }
            cos = lbl_8052EBC0[0xC000 >> 5].cos;
            sin = lbl_8052EBC0[0xC000 >> 5].sin;
            offsetX = delta.x * cos - delta.y * sin;
            offsetY = delta.x * sin + delta.y * cos;
            offsetX *= 7.0f;
            offsetY *= 7.0f;

            start.x = from->x;
            start.y = from->y;
            end.x = to->x;
            end.y = to->y;
            start.x += offsetX;
            start.y += offsetY;
            end.x += offsetX;
            end.y += offsetY;
            blocked = fn_801CFA70(self, &start, &end, layer);
            if (!blocked) {
                offsetX = -offsetX;
                offsetY = -offsetY;
                start.x = from->x;
                start.y = from->y;
                end.x = to->x;
                end.y = to->y;
                start.x += offsetX;
                start.y += offsetY;
                end.x += offsetX;
                end.y += offsetY;
                blocked = fn_801CFA70(self, &start, &end, layer);
            }
        }
    }
    return blocked;
}
