// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor_801D63D0 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x24];
    /* 0x3C */ Vec3f mVelocity;
} UnkActor_801D63D0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053F0D8; /* 1.0f */
extern const f32 lbl_8053F0FC; /* 3.0f */
extern const f32 lbl_8053F134; /* 1.2f */
extern const f32 lbl_8053F138; /* 2.0f */

void* fn_801F856C(void); /* actor manager */
s32 fn_801F8544(void* manager, s32 type, s32 arg2, Vec3f* pos, s32 params);
void* fn_801F666C(void* manager, s32 id);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053F0D8;
}

/* random number in [-1, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomSignedF(UnkStruct_8053AAF8* self) {
    return lbl_8053F138 * UnkStruct_8053AAF8_getRandomF(self) - lbl_8053F0D8;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
