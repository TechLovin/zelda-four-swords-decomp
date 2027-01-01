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

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xB4];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

/* Same actor as in text_802B6DAC.c, which draws it (wood_*.bti) */
typedef struct UnkActor_802B6DAC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x238 - 0x11D];
    /* 0x238 */ s32 unk_0x238; /* what it drops: 0 rupees, 2 a fairy */
    /* 0x23C */ u8 unk_0x23C[0x248 - 0x23C];
    /* 0x248 */ const char* unk_0x248; /* the first letter selects the effects */
} UnkActor_802B6DAC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const s32 lbl_8046CAF0[4]; /* rupee types */
extern const f32 lbl_80540A78; /* 1.0f */
extern const f32 lbl_80540A7C; /* 2.0f */
extern const f32 lbl_80540A80; /* 4.0f */
extern const f32 lbl_80540A84; /* 3.0f */

void fn_8013CC50(s32 layer, const Vec3f* pos, s32 id, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale);
void fn_801F0E34(UnkActor_802B6DAC* actor, u32 soundId, s32 arg2);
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
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_80540A78;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void UnkActor_setRandomVelocity(UnkActor_802B6DAC* self) {
    Vec3f velocity;

    velocity.z = lbl_80540A84 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8) + lbl_80540A84;
    velocity.y = lbl_80540A7C - lbl_80540A80 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    velocity.x = lbl_80540A7C - lbl_80540A80 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    Vec3f_copy(&self->mVelocity, &velocity);
}
