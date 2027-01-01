// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry; // size 0x8

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* the actor of text_801F4F28.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x18C - 0x18];
    /* 0x18C */ s32 unk_0x18C; // item drop table, 0 if none
} UnkActor; // only the start is known

extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80469D48[12];    // chance of a drop for each drop table
extern const u32 lbl_80469D78[12][8]; // the drops of each table

UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, u32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - 1.0f;
}

/* JMath's sine and cosine of an angle in degrees */
static inline f32 JMASinDegree(f32 degree) {
    if (degree < 0.0f) {
        return -lbl_8052EBC0[(s32)((-2048.0f / 360.0f) * degree) & 0x7FF].sin;
    }
    return lbl_8052EBC0[(s32)((2048.0f / 360.0f) * degree) & 0x7FF].sin;
}

static inline f32 JMACosDegree(f32 degree) {
    if (degree < 0.0f) {
        degree = -degree;
    }
    return lbl_8052EBC0[(s32)((2048.0f / 360.0f) * degree) & 0x7FF].cos;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(const __vec2x32float__*)&other->x;
    self->z = other->z;
}
