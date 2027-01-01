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
} SinCosEntry;

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 pad_0x48[0x23C - 0x48];
    /* 0x23C */ s32 mDirection;
    /* 0x240 */ s16 mAngle;
    /* 0x242 */ u8 pad_0x242[0x248 - 0x242];
    /* 0x248 */ s32 mMoveTimer;
    /* 0x24C */ u8 pad_0x24C[0x25C - 0x24C];
    /* 0x25C */ s32 mFrameTimer;
    /* 0x260 */ s32 mFrameDuration;
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mFrameIndex;
    /* 0x26C */ s32 mTexture;
    /* 0x270 */ u8 pad_0x270[0x27C - 0x270];
    /* 0x27C */ Vec3f mHome; // walks back to it when too far away
} UnkActor;

extern const s32 lbl_804745A8[4]; // textures by direction
extern const s32 lbl_80474BC4[4]; // frames
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80534C00[];         // atan table
extern f32 lbl_80539D44[];         // __float_epsilon
extern const f32 lbl_80542B0C;     // 0.0f
extern const f32 lbl_80542B50;     // radians to s16 angle
extern const f32 lbl_80542B6C;     // 32.0f
extern const f32 lbl_80542B80;     // 0.3f
extern const f32 lbl_80542B84;

f32 fn_80047204(const Vec3f* a, const Vec3f* b); // distance
f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
s32 fn_801CD664(s32 max);                        // random integer in [0, max)

static inline f32 Vec3f_lengthSq(const Vec3f* v) {
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline BOOL Vec3f_isZero(const Vec3f* v) {
    return Vec3f_lengthSq(v) <= lbl_80542B6C * lbl_80539D44[0];
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_80542B50;
}

static inline f32 sins(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 coss(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void setVelocityFromAngle(UnkActor* self) {
    self->mVelocity.x = lbl_80542B80 * coss(self->mAngle);
    self->mVelocity.y = lbl_80542B80 * sins(self->mAngle);
}

static inline void updateDirection(UnkActor* self) {
    u16 angle = atan2Angle(self->mVelocity.y, self->mVelocity.x);

    if (angle >= 0x2000 && angle < 0x6000) {
        self->mDirection = 0;
    } else if (angle >= 0x6000 && angle < 0xA000) {
        self->mDirection = 2;
    } else if (angle >= 0xA000 && angle < 0xE000) {
        self->mDirection = 1;
    } else {
        self->mDirection = 3;
    }
    self->mTexture = lbl_804745A8[self->mDirection];
}

static inline void updateFrame(UnkActor* self) {
    if (self->mFrameTimer == 0) {
        self->mFrameTimer = self->mFrameDuration;
        self->mFrameIndex++;
        if (self->mFrameIndex >= 4) {
            self->mFrameIndex = 0;
        }
        self->mFrame = lbl_80474BC4[self->mFrameIndex];
    }
}
