// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x2AD - 0x234];
    /* 0x2AD */ u8 unk_0x2AD; // number of points
    /* 0x2B0 */ Vec2f unk_0x2B0[32];
    /* 0x3B0 */ u8 unk_0x3B0;  // segment of the curve
    /* 0x3B4 */ f32 unk_0x3B4; // position in the segment, 0 to 16
} UnkActor;

extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_8053F5FC; // 0.0f
extern const f32 lbl_8053F600; // 1.0f
extern const f32 lbl_8053F604; // 1.0f / 16.0f
extern const f32 lbl_8053F60C; // 0.5f
extern const f32 lbl_8053F610; // 3.0f
extern const f32 lbl_8053F640; // 16.0f
extern const f32 lbl_8053F644; // 32.0f

f32 fn_801CD6D8(f32 p0, f32 p1, f32 p2, f32 p3, f32 t); // Catmull-Rom spline

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

#pragma gen_fsel on

static inline f32 maxf(f32 a, f32 b) {
    return a >= b ? a : b;
}

static inline f32 fastSqrt(f32 x) {
    f32 guess;

    if (x <= 0.0f) {
        return x;
    }
    guess = __frsqrte(x);
    return x * (0.5f * guess * (3.0f - x * (guess * guess)));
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

// Point of the curve at step / 16 of a segment. The curve's end points count twice.
static inline void getCurvePoint(UnkActor* self, u8 segment, u8 step, f32* outX, f32* outY) {
    f32 t;
    f32 x2, y2;
    f32 x3, y3;
    f32 x1, y1;
    f32 x0, y0;
    f32 x, y;

    switch (step) {
        case 0:
            x = self->unk_0x2B0[segment].x;
            y = self->unk_0x2B0[segment].y;
            break;
        case 16:
            x = self->unk_0x2B0[segment + 1].x;
            y = self->unk_0x2B0[segment + 1].y;
            break;
        default:
            if (segment == 0) {
                x0 = self->unk_0x2B0[0].x;
                y0 = self->unk_0x2B0[0].y;
            } else {
                x0 = self->unk_0x2B0[segment - 1].x;
                y0 = self->unk_0x2B0[segment - 1].y;
            }
            x1 = self->unk_0x2B0[segment].x;
            y1 = self->unk_0x2B0[segment].y;
            x2 = self->unk_0x2B0[segment + 1].x;
            y2 = self->unk_0x2B0[segment + 1].y;
            if (segment == self->unk_0x2AD - 2) {
                x3 = self->unk_0x2B0[segment + 1].x;
                y3 = self->unk_0x2B0[segment + 1].y;
            } else {
                x3 = self->unk_0x2B0[segment + 2].x;
                y3 = self->unk_0x2B0[segment + 2].y;
            }
            t = 0.0625f * step;
            y = fn_801CD6D8(y0, y1, y2, y3, t);
            x = fn_801CD6D8(x0, x1, x2, x3, t);
            break;
    }
    *outX = x;
    *outY = y;
}

#pragma use_lmw_stmw on
void fn_801E9224(UnkActor* self) {
    u8 finished;
    u8 segment;
    u8 step;
    f32 remaining;
    f32 x, y;
    f32 nextX, nextY;
    f32 curveX, curveY;
    f32 dx, dy;
    f32 distanceSq;
    f32 distance;

    if (self->unk_0x230 & 0x4000) {
        return;
    }

    finished = FALSE;
    remaining = maxf(lbl_8053F60C, 0.0f);
    while (remaining > 0.0f) {
        getCurvePoint(self, self->unk_0x3B0, self->unk_0x3B4, &x, &y);

        segment = self->unk_0x3B0;
        step = (s32)self->unk_0x3B4 + 1;
        if (step >= 16) {
            if (segment >= self->unk_0x2AD - 2) {
                finished = TRUE;
            } else {
                segment++;
                step -= 16;
            }
        }
        getCurvePoint(self, segment, step, &nextX, &nextY);

        curveX = nextX - x;
        curveY = nextY - y;
        dx = nextX - self->mPos.x;
        dy = nextY - self->mPos.y;
        distanceSq = dx * dx + dy * dy;
        distance = fastSqrt(distanceSq);
        if (remaining >= distance) {
            Vec3f_set(&self->mPos, nextX, nextY, 0.0f);
            if (finished) {
                self->unk_0x230 |= 0x4000;
                self->unk_0x3B0 = self->unk_0x2AD - 2;
                self->unk_0x3B4 = 16.0f;
                return;
            }
            remaining -= distance;
            self->unk_0x3B4 = step;
            self->unk_0x3B0 = segment;
        } else {
            if (!(distanceSq <= 32.0f * lbl_80539D44[0])) {
                distanceSq = invSqrt(distanceSq);
                dx *= distanceSq;
                dy *= distanceSq;
            }
            dx *= remaining;
            dy *= remaining;
            self->mPos.x += dx;
            self->mPos.y += dy;
            self->unk_0x3B4 += remaining * (1.0f / fastSqrt(curveX * curveX + curveY * curveY));
            return;
        }
    }
}
