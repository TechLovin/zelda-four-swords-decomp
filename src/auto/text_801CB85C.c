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

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern f32 lbl_80539D44[];         /* __float_epsilon */
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053EF60; /* 1.0f */
extern const f32 lbl_8053EF78; /* 32.0f */
extern const f32 lbl_8053EF7C; /* 0.0f */
extern const f32 lbl_8053EF80; /* 2.0f */
extern const f32 lbl_8053EF84; /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053EF88; /* 1.0f / 32768.0f */
extern const f32 lbl_8053EF8C; /* 0.5f */
extern const f32 lbl_8053EF90; /* 3.0f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053EF60;
}

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053EF84;
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

typedef struct SAngle {
    /* 0x0 */ s16 value; /* 0x8000 is half a turn */
} SAngle;

static inline f32 invSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_8053EF7C) {
        return x;
    }
    guess = __frsqrte(x);
    return lbl_8053EF8C * guess * (lbl_8053EF90 - x * (guess * guess));
}

u8 fn_801CB85C(const Vec2f* center, const Vec2f* velocity, Vec2f* pos, f32 radius, f32 speed) {
    u8 pushed = FALSE;
    f32 dx;
    f32 dy;
    f32 distanceSq;

    dy = pos->y - center->y;
    dx = pos->x - center->x;
    distanceSq = dx * dx + dy * dy;
    if (distanceSq <= lbl_8053EF78 * lbl_80539D44[0]) {
        Vec2f dir;

        dir.x = velocity->x;
        dir.y = velocity->y;
        pushed = TRUE;
        if (dir.x * dir.x + dir.y * dir.y <= lbl_8053EF78 * lbl_80539D44[0]) {
            dir.x = lbl_8053EF7C;
            dir.y = lbl_8053EF60;
        }
        if ((s32)(lbl_8053EF80 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) == 0) {
            dx = dir.x * cosShort(-0x2000) - dir.y * sinShort(-0x2000);
            dy = dir.x * sinShort(-0x2000) + dir.y * cosShort(-0x2000);
        } else {
            dx = dir.x * cosShort(0x2000) - dir.y * sinShort(0x2000);
            dy = dir.x * sinShort(0x2000) + dir.y * cosShort(0x2000);
        }
    } else if (distanceSq <= radius * radius) {
        SAngle angle;
        SAngle away;
        SAngle left;
        SAngle right;

        pushed = TRUE;
        angle.value = atan2Angle(velocity->x, velocity->y);
        away.value = atan2Angle(dx, dy);
        if (lbl_8053EF88 * fabsf((s16)(angle.value - away.value)) > lbl_8053EF8C) {
            f32 leftDistance;
            f32 rightDistance;

            left.value = angle.value + 0x4000;
            right.value = angle.value - 0x4000;
            rightDistance = fabsf((s16)(away.value - right.value));
            leftDistance = fabsf((s16)(away.value - left.value));
            if (lbl_8053EF88 * leftDistance < lbl_8053EF88 * rightDistance) {
                dx = sinShort(left.value);
                dy = cosShort(left.value);
            } else {
                dx = sinShort(right.value);
                dy = cosShort(right.value);
            }
        }
    }

    if (pushed) {
        f32 lengthSq = dx * dx + dy * dy;

        if (!(lengthSq <= lbl_8053EF78 * lbl_80539D44[0])) {
            f32 scale = dx * dx + dy * dy;

            scale = invSqrt(scale);
            dx *= scale;
            dy *= scale;
        }
        dx *= speed;
        dy *= speed;
        pos->x += dx;
        pos->y += dy;
    }
    return pushed;
}
