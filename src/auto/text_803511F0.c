// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x24; /* position the actor is put back to */
    /* 0x030 */ u8 unk_0x030[0x230 - 0x30];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x240 - 0x234];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x248 - 0x244];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x258 - 0x250];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x264 - 0x25C];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x274 - 0x26C];
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ u8 unk_0x278[0x282 - 0x278];
    /* 0x282 */ u8 unk_0x282;
    /* 0x283 */ u8 unk_0x283[0x28C - 0x283];
    /* 0x28C */ f32 unk_0x28C;
} UnkActor;

extern const f32 lbl_805425D8; /* 0.0f */
extern const f32 lbl_805425E8;
extern const f32 lbl_805425F0;
extern const f32 lbl_80542600; /* 0.5f */
extern const f32 lbl_80542604; /* 3.0f */
extern const f32 lbl_80542608;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 fastSqrt(f32 x) {
    f32 guess;

    if (x <= lbl_805425D8) {
        return x;
    }
    guess = __frsqrte(x);
    guess = lbl_80542600 * guess * (lbl_80542604 - x * (guess * guess));
    return x * guess;
}

static inline f32 distanceXY(const Vec3f* a, const Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return fastSqrt(square(dx) + square(dy));
}

static inline void Vec3f_copyPaired(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_803511F0(UnkActor* self) {
    f32 dx;
    f32 dy;

    fn_8013CC50(self->mLayer, &self->mPos, 0x97, 0, -3, NULL, NULL, 1, lbl_805425F0);
    fn_8013CC50(self->mLayer, &self->mPos, 0x98, 0, -3, NULL, NULL, 1, lbl_805425F0);
    self->unk_0x258 = 11;
    self->unk_0x282 = 0;
    self->unk_0x24C = 0;
    self->unk_0x230 = 7;
    self->unk_0x240 = 11;
    self->unk_0x248 = 10;
    self->unk_0x274 = -1;
    self->unk_0x268 = self->unk_0x264;
    dx = self->mPos.x - self->unk_0x24.x;
    dy = self->mPos.y - self->unk_0x24.y;
    if (fastSqrt(square(dx) + square(dy)) > lbl_80542608) {
        s32 layer;

        Vec3f_copy(&self->mPos, &self->unk_0x24);
        layer = self->mLayer;
        if (layer >= 8) {
            fn_801F9484(fn_801F856C(), 'KMRI', layer, &self->mPos, 0x83, -1, -1);
            self->unk_0x28C = lbl_805425F0;
        } else {
            fn_8013CC50(layer, &self->mPos, 0x503, 1, 0, NULL, NULL, 1, lbl_805425E8);
        }
        fn_801F0E34(self, 0x30003, 0);
    } else {
        Vec3f_copy(&self->mPos, &self->unk_0x24);
    }
    if (self->mLayer < 8) {
        self->unk_0x28C = lbl_805425D8;
    }
}
