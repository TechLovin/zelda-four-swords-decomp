// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x234 - 0x48];
    /* 0x234 */ s32 unk_0x234; /* frames left until unk_0x23C advances */
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C; /* 0-3 */
    /* 0x240 */ s32 unk_0x240; /* frames left until unk_0x244 advances */
    /* 0x244 */ s32 unk_0x244; /* 0-3 */
    /* 0x248 */ u8 unk_0x248[0x254 - 0x248];
    /* 0x254 */ f32 unk_0x254;
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80542720; /* 1.0f */
extern const f32 lbl_80542724;
extern const f32 lbl_80542728;

void fn_801F3668(UnkActor* self);

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80542720;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
