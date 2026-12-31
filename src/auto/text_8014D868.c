// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#define FP_NAN 1
#define FP_INFINITE 2
#define FP_ZERO 3
#define FP_NORMAL 4
#define FP_SUBNORMAL 5

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkWarp_8014D868 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x090; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x238 - 0x94];
    /* 0x238 */ Vec3f mDestPos;
} UnkWarp_8014D868;

typedef struct UnkActor_8014D868 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
} UnkActor_8014D868;

extern f32 lbl_80539D38[]; // __float_nan

void* fn_801F856C(void); /* actor manager */
s32 fn_801F7818(void* manager, s32 type, s32 layer, UnkWarp_8014D868** actors, s32 excludeId);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline int fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7F800000) {
    case 0x7F800000:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_NAN;
        } else {
            return FP_INFINITE;
        }
        break;
    case 0:
        if (*(s32*)&x & 0x007FFFFF) {
            return FP_SUBNORMAL;
        } else {
            return FP_ZERO;
        }
        break;
    }
    return FP_NORMAL;
}

static inline f32 sqrtf(f32 x) {
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x < 0.0) {
        return lbl_80539D38[0];
    } else if (fpclassifyf(x) == FP_NAN) {
        return lbl_80539D38[0];
    }
    return x;
}

/* layer a warp leads to, from its spawn parameters */
static inline s32 UnkWarp_8014D868_getDestLayer(const UnkWarp_8014D868* self) {
    s32 layer = (self->unk_0x090 >> 24) & 7;

    return layer == 0 ? layer : layer + 7;
}

void fn_8014D868(UnkActor_8014D868* self, const Vec3f* pos) {
    UnkWarp_8014D868* warps[1024];
    s32 count = fn_801F7818(fn_801F856C(), 'WARP', self->mLayer, warps, -1);
    UnkWarp_8014D868** it = warps;
    s32 i;

    for (i = 0; i < count; it++, i++) {
        if (*it != NULL) {
            UnkWarp_8014D868* warp = *it;

            if (warp != NULL) {
                f32 dx = warp->mPos.x - pos->x;
                f32 dy = warp->mPos.y - pos->y;

                if (sqrtf(dx * dx + dy * dy) < 24.0f) {
                    const Vec3f* destPos = &warp->mDestPos;
                    s32 layer = UnkWarp_8014D868_getDestLayer(warp);

                    fn_801F9484(fn_801F856C(), 'HBMB', layer, destPos, 12, -1, -1);
                }
            }
        }
    }
}
