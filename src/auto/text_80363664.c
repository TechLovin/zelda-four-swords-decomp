// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 pad_0x48[0x23C - 0x48];
    /* 0x23C */ s32 mDirection;
    /* 0x240 */ u8 pad_0x240[0x248 - 0x240];
    /* 0x248 */ s32 mMoveTimer;
    /* 0x24C */ u8 pad_0x24C[0x25C - 0x24C];
    /* 0x25C */ s32 mFrameTimer;
    /* 0x260 */ u8 pad_0x260[0x264 - 0x260];
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mFrameIndex;
    /* 0x26C */ s32 mTexture;
    /* 0x270 */ const s8* mFrameDurations; // ends with a negative value
    /* 0x274 */ const s8* mFrames;
} UnkActor;

extern const s32 lbl_804745B8[];
extern Vec3f lbl_8050C088[4];  // velocity by direction
extern f32 lbl_80539D44[];     // __float_epsilon
extern const f32 lbl_80542B0C; // 0.0f
extern const f32 lbl_80542B6C; // 32.0f

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);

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

static inline void startWalking(UnkActor* self) {
    s32 prevTexture = self->mTexture;

    do {
        const Vec3f* velocity;

        self->mDirection = fn_801CD664(4);
        velocity = &lbl_8050C088[self->mDirection];
        self->mVelocity.x = velocity->x;
        self->mVelocity.y = velocity->y;
        self->mVelocity.z = velocity->z;
        self->mMoveTimer = fn_801CD664(20) + 30;
        self->mTexture = lbl_804745B8[20 + self->mDirection];
    } while (self->mTexture == prevTexture);
}

static inline void stopWalking(UnkActor* self) {
    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_80542B0C;
    self->mMoveTimer = fn_801CD664(10) + 15;
    self->mFrame = 0;
}

static inline void updateFrame(UnkActor* self) {
    if (self->mFrameTimer == 0) {
        self->mFrameIndex++;
        if (self->mFrameDurations[self->mFrameIndex] < 0) {
            self->mFrameIndex = 0;
        }
        self->mFrameTimer = self->mFrameDurations[self->mFrameIndex];
        self->mFrame = self->mFrames[self->mFrameIndex];
    }
}

/* Alternates between standing and walking in a random direction. */
void fn_80363664(UnkActor* self) {
    if (self->mMoveTimer == 0) {
        if (Vec3f_isZero(&self->mVelocity)) {
            startWalking(self);
        } else {
            stopWalking(self);
        }
    }

    if (!Vec3f_isZero(&self->mVelocity)) {
        if (fn_801F2618(self, NULL, 0)) {
            stopWalking(self);
        } else {
            Vec3f_add(&self->mPos, &self->mVelocity);
            updateFrame(self);
        }
    }
}
