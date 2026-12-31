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

typedef struct UnkStruct_80320024 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x19C];
    /* 0x230 */ Vec3f unk_0x230;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246[0x2];
    /* 0x248 */ u32 unk_0x248;
    /* 0x24C */ u32 unk_0x24C;
    /* 0x250 */ u32 unk_0x250;
    /* 0x254 */ u8 unk_0x254;
    /* 0x255 */ u8 unk_0x255;
} UnkStruct_80320024;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541AA0; /* 1.0f */
extern const f32 lbl_80541AC8; /* 0.5f */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541AA0;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
