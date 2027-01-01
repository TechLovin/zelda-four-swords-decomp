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
extern const f32 lbl_8053EFF4;

u8 fn_801CFA70(UnkActor* self, const Vec2f* from, const Vec2f* to, s32 layer);

static inline f32 lengthSquared(f32 x, f32 y) {
    return x * x + y * y;
}

static inline BOOL isZero(f32 x, f32 y) {
    return lengthSquared(x, y) <= lbl_8053EFE0 * lbl_80539D44[0];
}

static inline void scaleXY(f32* x, f32* y, f32 scale) {
    *x *= scale;
    *y *= scale;
}

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= 0.0f) {
        return x;
    }
    guess = __frsqrte(x);
    x = 0.5f * guess * (3.0f - x * (guess * guess));
    return x;
}

u8 fn_801CF888(UnkActor* self, const Vec2f* from, const Vec2f* to, s32 layer) {
    u8 blocked = fn_801CFA70(self, from, to, layer);

    if (!blocked) {
        f32 length;
        f32 x;
        f32 y;
        BOOL zero;

        y = to->y - from->y;
        x = to->x - from->x;
        length = lengthSquared(x, y);
        zero = length <= 32.0f * lbl_80539D44[0] ? TRUE : FALSE;
        zero = isZero(x, y);
        if (!zero) {
            Vec2f start;
            Vec2f end;
            f32 cos;
            f32 sin;
            f32 offsetX;
            f32 offsetY;

            if (!(length <= lbl_8053EFE0 * lbl_80539D44[0])) {
                length = invSqrt(length);
                x *= length;
                y *= length;
            }
            cos = lbl_8052EBC0[0xC000 >> 5].cos;
            sin = lbl_8052EBC0[0xC000 >> 5].sin;
            offsetX = x * cos - y * sin;
            offsetY = x * sin + y * cos;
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
