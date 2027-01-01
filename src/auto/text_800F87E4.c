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

typedef struct UnkActor_800F87E4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x18C - 0x48];
    /* 0x18C */ s32 unk_0x18C;
    /* 0x190 */ u8 unk_0x190[0x247 - 0x190];
    /* 0x247 */ u8 unk_0x247;
} UnkActor_800F87E4;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053BFA0; /* 3.0f */
extern const f32 lbl_8053BFA4; /* 4.0f */
extern const f32 lbl_8053BFCC; /* 1.0f */
extern const f32 lbl_8053BFEC; /* 1.3f */
extern const f32 lbl_8053BFF0; /* 2.0f */
extern const f32 lbl_8053BFF4; /* 5.0f */

u32 fn_80067334(f64 value); /* __cvt_fp2unsigned */
void fn_801F4F28(void* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053BFCC;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void UnkActor_setRandomVelocity(UnkActor_800F87E4* self) {
    Vec3f velocity;

    velocity.z = lbl_8053BFA0 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_8053BFA0;
    velocity.y = lbl_8053BFF0 - lbl_8053BFA4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    velocity.x = lbl_8053BFF0 - lbl_8053BFA4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    Vec3f_copy(&self->mVelocity, &velocity);
}

void fn_800F87E4(UnkActor_800F87E4* self) {
    s32 params;
    s32 id;

    if (self->unk_0x247 == 0x14) {
        params = 4;
    } else {
        params = fn_80067334(lbl_8053BFEC * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) + 1;
    }

    id = fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer, &self->mPos, params);
    if (id >= 0) {
        UnkActor_800F87E4* rupee = fn_801F666C(fn_801F856C(), id);
        Vec3f velocity;

        velocity.z = lbl_8053BFA0 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_8053BFA0;
        velocity.y = lbl_8053BFF0 - lbl_8053BFA4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
        velocity.x = lbl_8053BFF0 - lbl_8053BFA4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
        Vec3f_copy(&rupee->mVelocity, &velocity);
    }

    if ((s32)(lbl_8053BFF4 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8)) == 3) {
        fn_801F9484(fn_801F856C(), 'HART', self->mLayer, &self->mPos, 0, -1, -1);
    }

    self->unk_0x18C = 0;
    fn_801F4F28(self);
}
