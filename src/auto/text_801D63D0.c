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

typedef struct Vec3fPair {
    __vec2x32float__ xy;
    f32 z;
} Vec3fPair;

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    ((Vec3fPair*)dst)->xy = ((const Vec3fPair*)src)->xy;
    dst->z = src->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_801D63D0(UnkActor_801D63D0* self) {
    s32 i;

    for (i = 0; i < 5; i++) {
        s32 id = fn_801F8544(fn_801F856C(), 'RUPY', self->unk_0x04, &self->mPos, 2);

        if (id >= 0) {
            UnkActor_801D63D0* rupee = fn_801F666C(fn_801F856C(), id);

            if (rupee != NULL) {
                Vec3f velocity;

                velocity.z = lbl_8053F0FC * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_8053F0FC;
                velocity.y = lbl_8053F134 * UnkStruct_8053AAF8_getRandomSignedF(lbl_8053AAF8);
                velocity.x = lbl_8053F134 * UnkStruct_8053AAF8_getRandomSignedF(lbl_8053AAF8);
                Vec3f_copy(&rupee->mVelocity, &velocity);
            }
        }
    }
}
