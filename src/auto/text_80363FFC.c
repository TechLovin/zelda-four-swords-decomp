// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

typedef struct UnkWalker {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x238 - 0x48];
    /* 0x238 */ s32 mType;
    /* 0x23C */ s32 mDirection;
    /* 0x240 */ u8 unk_0x240[0x25C - 0x240];
    /* 0x25C */ s32 mFrameTimer;
    /* 0x260 */ s32 mFrameDuration;
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mFrameIndex;
    /* 0x26C */ s32 mAnim;
    /* 0x270 */ const s8* mDurations; /* ends with a negative value */
    /* 0x274 */ const s8* mFrames;
    /* 0x278 */ u8 unk_0x278[0x27A - 0x278];
    /* 0x27A */ u16 mTile; /* tile in front */
} UnkWalker;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const s32 lbl_80474598[4]; /* first frame by direction: { 6, 9, 3, 0 } */
extern Vec3f lbl_8050C028;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_80542B0C;     /* 0.0f */
extern const f32 lbl_80542B50;     /* 32768.0f / 3.1415927f */
extern const f32 lbl_80542B94;     /* 24.0f */
extern const f32 lbl_80542B98;     /* 3.0f */
extern const f32 lbl_80542B9C;     /* 0.125f */
extern const f32 lbl_80542BA0;     /* 1808.0f */
extern const f32 lbl_80542BA4;     /* 3296.0f */
extern const f32 lbl_80542BA8;     /* 6.28318f, 2 * pi */
extern const f32 lbl_80542BAC;     /* 65536.0f */
extern const f32 lbl_80542BB0;     /* 1.3f */

f32 fn_80047204(const Vec3f* a, const Vec3f* b); /* distance */
f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
s32 fn_802F9908(void* self, s32 layer, s32 index);

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);

    return radians * lbl_80542B50;
}

static inline f32 sinShort(s32 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s32 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline f32 fastReciprocal(f32 value) {
    return __fres(value);
}

/* moves pos to the point of the circle around center at angle */
static inline void setCirclePos(Vec3f* pos, const Vec3f* center, f32 radius, s32 angle) {
    pos->x = radius * cosShort(angle) + center->x;
    pos->y = radius * sinShort(angle) + center->y;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline s32 getTileIndex(s32 x, s32 y) {
    return ((y & 0x100) << 1) | (x & 0x100) | (y & 0xF0) | ((x >> 4) & 0xF);
}

void fn_80363FFC(UnkWalker* self) {
    Vec3f center;
    s32 x;
    s32 y;

    if (0.0f == self->mVelocity.x) {
        x = self->mPos.x;
        if (self->mVelocity.y < 0.0f) {
            y = self->mPos.y - lbl_80542B94;
        } else {
            y = lbl_80542B94 + self->mPos.y;
        }
    } else {
        y = self->mPos.y;
        if (self->mVelocity.x < 0.0f) {
            x = self->mPos.x - lbl_80542B94;
        } else {
            x = lbl_80542B94 + self->mPos.x;
        }
    }

    if (0.0f == self->mVelocity.z && 0.0f == self->mPos.z) {
        self->mTile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, getTileIndex(x, y)) & 0x3FF;
        if (self->mTile == 0x1A8) {
            self->mFrame = 0;
            self->mVelocity.z = lbl_80542B98;
        }
    } else {
        if (self->mPos.z > 0.0f) {
            self->mVelocity.z -= lbl_80542B9C;
        } else {
            self->mPos.z = 0.0f;
            self->mVelocity.z = 0.0f;
        }
        self->mFrame = 0;
        self->mFrameTimer = 1;
    }

    Vec3f_set(&center, lbl_80542BA0, lbl_80542BA4, 0.0f);
    if (self->mPos.x >= center.x) {
        if (self->mPos.y < center.y) {
            s32 startAngle = atan2Angle(self->mPos.y - center.y, self->mPos.x - center.x);
            f32 radius = fn_80047204(&self->mPos, &center);
            f32 invCircumference = __fres(lbl_80542BA8 * radius);
            s32 turn = lbl_80542BAC * (invCircumference * lbl_80542BB0);
            s32 angle = startAngle + turn;

            self->mPos.x = radius * cosShort(angle) + center.x;
            self->mPos.y = radius * sinShort(angle) + center.y;
            if ((u16)angle >= 0xE000) {
                self->mDirection = 0;
                if (self->mType == 0) {
                    self->mAnim = 0x32F;
                } else {
                    self->mAnim = 0x33B;
                }
                self->mAnim += lbl_80474598[self->mDirection];
            }
            self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = 0.0f;
        } else {
            self->mVelocity.x = lbl_8050C028.x;
            self->mVelocity.y = lbl_8050C028.y;
            self->mVelocity.z = lbl_8050C028.z;
        }
    }
    Vec3f_add(&self->mPos, &self->mVelocity);

    if (self->mFrameTimer == 0) {
        self->mFrameIndex++;
        if (self->mDurations[self->mFrameIndex] < 0) {
            self->mFrameIndex = 0;
        }
        self->mFrameTimer = self->mDurations[self->mFrameIndex];
        self->mFrame = self->mFrames[self->mFrameIndex];
    }
}
