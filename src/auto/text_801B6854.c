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
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x94 - 0x48];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x230 - 0x96];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimers[3];
    /* 0x240 */ u8 unk_0x240[0x24C - 0x240];
    /* 0x24C */ Vec3f mTargetVelocity;
    /* 0x258 */ Vec3f mScale;
    /* 0x264 */ Vec3f mTargetScale;
} UnkActor;

extern const f32 lbl_8053EA98;
extern const f32 lbl_8053EA9C;
extern const f32 lbl_8053EAA0;
extern const f32 lbl_8053EAA4;
extern const f32 lbl_8053EAA8;
extern const f32 lbl_8053EAAC;
extern const f32 lbl_8053EAB0;
extern const f32 lbl_8053EAB4;

void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}
