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

typedef struct UnkActor_8022A83C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams; /* bits 0-1: player, bits 2-7: kind */
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x11C - 0x10C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x11F - 0x11D];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x230 - 0x120];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkActor_8022A83C;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053FFD8; /* 1.0f */
extern const f32 lbl_8053FFE0; /* 2.0f */
extern const f32 lbl_8053FFE8; /* 16.0f */
extern const f32 lbl_8053FFEC; /* 4.0f */
extern const f32 lbl_8053FFF0; /* 10.0f */
extern const f32 lbl_8053FFF4; /* 20.0f */
extern const f32 lbl_8053FFF8; /* 5.0f */

u8 fn_8022F514(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053FFD8;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline s32 UnkActor_getKind(const UnkActor_8022A83C* self) {
    return (self->mParams >> 2) & 0x3F;
}

static inline s32 UnkActor_getPlayer(const UnkActor_8022A83C* self) {
    return self->mParams & 3;
}
