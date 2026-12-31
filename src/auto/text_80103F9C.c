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

typedef struct UnkActor_80103F9C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x090; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ Vec3f unk_0x238;
    /* 0x244 */ Vec3f unk_0x244;
    /* 0x250 */ Vec3f unk_0x250;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ UnkEffect* mEffect;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270[0x288 - 0x270];
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ Vec3f unk_0x28C;
} UnkActor_80103F9C;

extern const f32 lbl_8053C1D0;
extern const f32 lbl_8053C1D8;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void fn_80103F9C(UnkActor_80103F9C* self) {
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->mEffect = NULL;
    self->unk_0x234 = self->unk_0x090 & 0xF;
    self->unk_0x25C = (self->unk_0x090 >> 22) & 0x1F;
    switch (self->unk_0x234) {
        case 0:
            self->unk_0x288 = 0;
            self->unk_0x264 = 0;
            self->unk_0x268 = 0;
            self->unk_0x26C = 0;
            Vec3f_set(&self->unk_0x28C, lbl_8053C1D0, lbl_8053C1D0, lbl_8053C1D0);
            Vec3f_copy(&self->unk_0x238, &self->mPos);
            Vec3f_copy(&self->unk_0x244, &self->mPos);
            Vec3f_copy(&self->unk_0x250, &self->mPos);
            break;
        case 1:
            break;
        case 2:
            self->mEffect = fn_8013CC50(self->mLayer, &self->mPos, 0x496, 1, 0, NULL, NULL, 1, lbl_8053C1D8);
            break;
    }
}
