// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Rect {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} Rect;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor_803450AC {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x48];
    /* 0x060 */ Rect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x20];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x74];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x88];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x9B];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254[7];
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ f32 unk_0x278[7];
    /* 0x294 */ s16 unk_0x294[7];
    /* 0x2A2 */ s16 unk_0x2A2;
    /* 0x2A4 */ Vec3f unk_0x2A4[7];
    /* 0x2F8 */ Vec3f unk_0x2F8[7];
    /* 0x34C */ Vec3f unk_0x34C[7];
} UnkActor_803450AC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80542350;
extern const f32 lbl_80542358;
extern const f32 lbl_80542364;
extern const f32 lbl_8054238C;
extern const f32 lbl_80542390;
extern const f32 lbl_80542394;
extern const f32 lbl_80542398;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80542358;
}

typedef struct Vec3fPair {
    __vec2x32float__ xy;
    f32 z;
} Vec3fPair;

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    ((Vec3fPair*)dst)->xy = ((const Vec3fPair*)src)->xy;
    dst->z = src->z;
}

static inline void Rect_set(Rect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

