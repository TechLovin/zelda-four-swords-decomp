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

typedef struct UnkActor_8033C968 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x90 - 0x48];
    /* 0x090 */ u32 unk_0x090; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s16 unk_0x244;
    /* 0x248 */ Vec3f unk_0x248;
    /* 0x254 */ UnkEffect* mEffect1;
    /* 0x258 */ UnkEffect* mEffect2;
} UnkActor_8033C968;

extern const f32 lbl_80542178;
extern const f32 lbl_8054218C;
extern const f32 lbl_80542190;
extern const f32 lbl_80542194;
extern const f32 lbl_80542198;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void fn_8033C968(UnkActor_8033C968* self) {
    self->unk_0x240 = self->unk_0x090 & 3;
    self->unk_0x108 = 8;
    self->unk_0x23C = 0;
    Vec3f_set(&self->unk_0x248, lbl_80542190, lbl_80542190, lbl_80542190);
    Vec3f_set(&self->unk_0x03C, lbl_80542190, lbl_80542190, lbl_80542190);
    self->unk_0x03C.x = lbl_8054218C;
    self->unk_0x248.z = lbl_80542194;
    self->unk_0x03C.y = lbl_80542198;
    self->unk_0x234 = 0;
    self->unk_0x238 = 180;
    self->unk_0x244 = 0;
    self->unk_0x230 = 0;
    self->mEffect1 = fn_8013CC50(self->mLayer, &self->mPos, 0x183, 0, 0, NULL, NULL, 1, lbl_80542178);
    self->mEffect2 = fn_8013CC50(self->mLayer, &self->mPos, 0x184, 0, 0, NULL, NULL, 1, lbl_80542178);
}
