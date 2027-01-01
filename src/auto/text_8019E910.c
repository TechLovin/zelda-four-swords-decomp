// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* Initialised by fn_801A033C. */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x198 - 0x11D];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x268 - 0x234];
    /* 0x268 */ s32 mType;
    /* 0x26C */ u8 unk_0x26C[0x290 - 0x26C];
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ f32 unk_0x294;
    /* 0x298 */ f32 unk_0x298;
    /* 0x29C */ f32 unk_0x29C;
    /* 0x2A0 */ Vec3f mTargetVelocity;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053E460; /* 1.0f */
extern const f32 lbl_8053E464; /* 0.0f */
extern const f32 lbl_8053E46C;
extern const f32 lbl_8053E470;
extern const f32 lbl_8053E474; /* 2.0f */
extern const f32 lbl_8053E478; /* 4.0f */
extern const f32 lbl_8053E47C; /* 10.0f */
extern const f32 lbl_8053E480; /* 5.0f */
extern const f32 lbl_8053E484;
extern const f32 lbl_8053E488; /* 3.0f */

void fn_8019EC04(UnkActor* self);
void fn_8019EE74(UnkActor* self);
void fn_8019F3AC(UnkActor* self);
void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053E460;
}
