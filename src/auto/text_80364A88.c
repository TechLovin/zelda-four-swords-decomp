// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkWalkAnims {
    /* 0x00 */ s32 walk[4][4];
    /* 0x40 */ s32 stand[4];
} UnkWalkAnims;

typedef struct UnkWalkTables {
    /* 0x000 */ u8 unk_0x000[0x228];
    /* 0x228 */ UnkWalkAnims anims;
    /* 0x278 */ u8 unk_0x278[0x748 - 0x278];
    /* 0x748 */ s32 frames[4];
    /* 0x758 */ s32 type1Timers[4];
    /* 0x768 */ s32 timers[4];
} UnkWalkTables;

typedef struct UnkWalker {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x238 - 0x48];
    /* 0x238 */ s32 mType;
    /* 0x23C */ s32 mStep;
    /* 0x240 */ u8 unk_0x240[0x248 - 0x240];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x25C - 0x24C];
    /* 0x25C */ s32 mFrameTimer;
    /* 0x260 */ s32 mFrameDuration;
    /* 0x264 */ s32 mFrame;
    /* 0x268 */ s32 mFrameIndex;
    /* 0x26C */ s32 mAnim;
    /* 0x270 */ u8 unk_0x270[0x2F4 - 0x270];
    /* 0x2F4 */ const f32* mStepDistance;
    /* 0x2F8 */ f32 mDistance;
} UnkWalker;

extern const UnkWalkTables lbl_80474320;
extern const f32 lbl_80542B0C; /* 0.0f */
extern const f32 lbl_80542B5C; /* -1.0f */

f32 fn_80047090(const Vec3f* vec); /* PSVECMag */

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}
