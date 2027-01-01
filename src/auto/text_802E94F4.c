// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec2f {
    Vec2f() {}
    Vec2f(const Vec2f& other) {
        x = other.x;
        y = other.y;
    }

    Vec2f& add(f32 dx, f32 dy) {
        x += dx;
        y += dy;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
}; // size 0x8

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct Rectf {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
}; // size 0x10

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
};

struct UnkActor {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ Vec3f mVelocity;
};

// Camera actor, same object as in text_802EACC8.c.
struct UnkStruct_802EACC8 {
    /* 0x000 */ u8 unk_0x000[0x240];
    /* 0x240 */ UnkActor* mTarget;
    /* 0x244 */ Vec2f mTargetPos;
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ Vec2f mCenter;
    /* 0x258 */ u8 unk_0x258[0x260 - 0x258];
    /* 0x260 */ Rectf mBounds;
    /* 0x270 */ f32 mViewWidth;
    /* 0x274 */ f32 mTargetViewWidth;
    /* 0x278 */ f32 mViewWidthStep;
    /* 0x27C */ u8 unk_0x27C[0x298 - 0x27C];
    /* 0x298 */ u8 mIsAtTarget;
};

struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x164];
    /* 0x164 */ Rectf unk_0x164;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80534C00[];         // atan table
extern const f32 lbl_805412EC;     // 0.0f
extern const f32 lbl_805412F8;     // -30.0f
extern const f32 lbl_805412FC;     // 0.5f
extern const f32 lbl_80541300;     // 3.0f
extern const f32 lbl_80541304;     // 1.5f
extern const f32 lbl_80541308;     // 2.0f
extern const f32 lbl_8054130C;     // 0.1f
extern const f32 lbl_80541310;     // 2.5f
extern const f32 lbl_80541314;     // 32768.0f / 3.1415927f

f32 fn_80047090(const Vec3f* vec);                                       // PSVECMag
f32 fn_80093340(const f32* table, f32 y, f32 x);                         // atan2, in radians
void fn_8030C7C4(UnkStruct_8053AB10_24* view, const Vec2f* center, f32 width); // sets the camera's view
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

// Keeps a view of that half size inside the bounds.
static inline void clampCenter(Vec2f& center, const Rectf& bounds, f32 halfWidth, f32 halfHeight) {
    if (center.x + halfWidth >= bounds.right) {
        center.x = bounds.right - halfWidth;
    } else if (center.x - halfWidth <= bounds.left) {
        center.x = bounds.left + halfWidth;
    }
    if (center.y + halfHeight >= bounds.bottom) {
        center.y = bounds.bottom - halfHeight;
    } else if (center.y - halfHeight <= bounds.top) {
        center.y = bounds.top + halfHeight;
    }
}

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 fastSqrt(f32 x) {
    if (x <= lbl_805412EC) {
        return x;
    }
    f32 guess = __frsqrte(x);
    return x * (lbl_805412FC * guess * (lbl_80541300 - x * (guess * guess)));
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_80541314;
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802E94F4(UnkStruct_802EACC8* self) {
    f32 targetX;
    f32 targetY;

    targetY = self->mTargetPos.y;
    targetX = self->mTargetPos.x;
    if (self->mIsAtTarget) {
        self->mCenter.x = targetX;
        self->mCenter.y = targetY;
    } else {
        Vec3f velocity;
        Vec3f_copy(&velocity, &self->mTarget->mVelocity);
        f32 distance = fastSqrt(square(self->mCenter.x - targetX) + square(self->mCenter.y - targetY));
        f32 speed = fn_80047090(&velocity);

        if (distance <= lbl_80541304 * speed) {
            self->mCenter.x = targetX;
            self->mCenter.y = targetY;
            self->mIsAtTarget = TRUE;
        } else if (distance <= lbl_80541308 * speed) {
            self->mCenter.x += lbl_805412FC * (self->mTargetPos.x - self->mCenter.x);
            self->mCenter.y += lbl_805412FC * (self->mTargetPos.y - self->mCenter.y);
        } else if (lbl_8054130C * distance < lbl_80541310) {
            self->mCenter.x += lbl_8054130C * (self->mTargetPos.x - self->mCenter.x);
            self->mCenter.y += lbl_8054130C * (self->mTargetPos.y - self->mCenter.y);
        } else {
            s16 angle = atan2Angle(self->mTargetPos.y - self->mCenter.y, self->mTargetPos.x - self->mCenter.x);

            self->mCenter.x += lbl_80541310 * cosShort(angle);
            self->mCenter.y += lbl_80541310 * sinShort(angle);
        }
    }

    Vec2f center = Vec2f(self->mCenter).add(lbl_805412EC, lbl_805412F8);
    Rectf view = lbl_8053AB10->unk_0x24->unk_0x164;
    f32 halfHeight;
    f32 halfWidth;

    halfWidth = (view.right - view.left) / 2.0f;
    halfHeight = (view.bottom - view.top) / 2.0f;
    if (center.x + halfWidth >= self->mBounds.right) {
        center.x = self->mBounds.right - halfWidth;
    } else if (center.x - halfWidth <= self->mBounds.left) {
        center.x = self->mBounds.left + halfWidth;
    }
    if (center.y + halfHeight >= self->mBounds.bottom) {
        center.y = self->mBounds.bottom - halfHeight;
    } else if (center.y - halfHeight <= self->mBounds.top) {
        center.y = self->mBounds.top + halfHeight;
    }

    if (self->mViewWidth != self->mTargetViewWidth) {
        self->mViewWidth += self->mViewWidthStep;
        if (self->mViewWidthStep < lbl_805412EC) {
            if (self->mViewWidth < self->mTargetViewWidth) {
                self->mViewWidth = self->mTargetViewWidth;
            }
        } else if (self->mViewWidth > self->mTargetViewWidth) {
            self->mViewWidth = self->mTargetViewWidth;
        }
    }
    fn_8030C7C4(lbl_8053AB10->unk_0x24, &center, (s32)self->mViewWidth);
}
#pragma cplusplus reset
