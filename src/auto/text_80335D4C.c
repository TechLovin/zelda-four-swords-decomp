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

typedef struct UnkStruct_80335D4C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x1C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x17C];
    /* 0x230 */ Vec3f unk_0x230;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246;
    /* 0x247 */ u8 unk_0x247;
    /* 0x248 */ u8 unk_0x248;
} UnkStruct_80335D4C;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541FF8; /* 1.0f */
extern const f32 lbl_80542020;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80541FF8;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    f32 z = src->z;
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma push
#pragma opt_propagation off
void fn_80335D4C(UnkStruct_80335D4C* self) {
    self->unk_0x0B0 = 0x2000;
    Vec3f_copy(&self->unk_0x230, &self->mPos);
    self->unk_0x23C = lbl_80542020;
    self->unk_0x244 = self->mParams >> 8;
    self->unk_0x245 = self->mParams >> 16;
    self->unk_0x240 = self->unk_0x245 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    self->unk_0x246 = 5;
    self->unk_0x247 = self->mParams & 0xF;
    self->unk_0x248 = (self->mParams >> 4) & 0xF;
}
