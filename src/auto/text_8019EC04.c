// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Initialised by fn_801A033C. */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x108 - 0x9C];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x11C - 0x10C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mTimers[4];
    /* 0x248 */ u8 unk_0x248[0x264 - 0x248];
    /* 0x264 */ s32 unk_0x264; /* animation frame, 0 or 1 */
    /* 0x268 */ u8 unk_0x268[0x290 - 0x268];
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ f32 unk_0x294;
    /* 0x298 */ f32 unk_0x298;
    /* 0x29C */ f32 unk_0x29C;
    /* 0x2A0 */ Vec3f mTargetVelocity;
} UnkActor;

extern const f32 lbl_8053E460; /* 1.0f */
extern const f32 lbl_8053E46C;
extern const f32 lbl_8053E474;
extern const f32 lbl_8053E48C;
extern const f32 lbl_8053E490;
extern const f32 lbl_8053E494;
extern const f32 lbl_8053E498;
extern const f32 lbl_8053E49C;
extern const f32 lbl_8053E4A0;

void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
