// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect; // size 0x10

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024; // set to mPos
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ Rect unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0xC0 - 0xB4];
    /* 0x0C0 */ s32 unk_0x0C0;
    /* 0x0C4 */ u8 unk_0x0C4[0x230 - 0xC4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240[3];
    /* 0x24C */ s32 unk_0x24C[3];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u16 unk_0x25C;
    /* 0x25E */ u8 unk_0x25E;
    /* 0x260 */ s32 mIsLarge; // bit 4 of mParams
    /* 0x264 */ s32 mKind;    // low 4 bits of mParams
    /* 0x268 */ u16 unk_0x268;
    /* 0x26A */ u16 unk_0x26A;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ Vec3f unk_0x274;
    /* 0x280 */ Vec3f unk_0x280; // start position
} UnkActor;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053D520; /* 0.0f */
extern const f32 lbl_8053D528; /* 1.0f */
extern const f32 lbl_8053D538;
extern const f32 lbl_8053D56C; /* -8.0f */
extern const f32 lbl_8053D570;
extern const f32 lbl_8053D574;
extern const f32 lbl_8053D578;
extern const f32 lbl_8053D57C;
extern const f32 lbl_8053D580; /* 512.0f */
extern const f32 lbl_8053D584;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053D528;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)src;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)dst = xy;
}
