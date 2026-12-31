// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_801D74E0 {
    /* 0x00 */ s32 mIds[16];
    /* 0x40 */ s32 mLayer;
    /* 0x44 */ s32 unk_0x44;
    /* 0x48 */ Vec3f mPos;
    /* 0x54 */ s16 unk_0x54;
    /* 0x56 */ s16 unk_0x56;
    /* 0x58 */ u8 unk_0x58;
    /* 0x5C */ f32 unk_0x5C;
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ s32 unk_0x64;
} UnkStruct_801D74E0;

extern const f32 lbl_8053F150;
extern const f32 lbl_8053F16C;
extern const f32 lbl_8053F170;

u8 fn_801CD2F8(s32 layer);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

/* same code as fn_801D76B4 */
static inline void UnkStruct_801D74E0_init(UnkStruct_801D74E0* __restrict self) {
    int i;

    for (i = 0; i < 16; i++) {
        self->mIds[i] = -1;
    }
    self->mLayer = 0;
    self->unk_0x44 = 0;
    self->mPos.x = lbl_8053F150;
    self->mPos.y = lbl_8053F150;
    self->mPos.z = lbl_8053F150;
    self->unk_0x54 = 0;
    self->unk_0x56 = 0;
    self->unk_0x58 = 0;
    self->unk_0x5C = lbl_8053F150;
    self->unk_0x60 = lbl_8053F150;
    self->unk_0x64 = 0;
}

static inline void UnkStruct_801D74E0_setup(UnkStruct_801D74E0* self, s32 layer, f32 x, f32 y, f32 z) {
    UnkStruct_801D74E0_init(self);
    self->mLayer = layer;
    Vec3f_set(&self->mPos, x, y, z);
}

void fn_801D74E0(UnkStruct_801D74E0* __restrict self, const Vec3f* __restrict pos, s32 layer) {
    s32 count;
    int i;

    for (i = 0; i < 16; i++) {
        self->mIds[i] = -1;
    }
    self->mLayer = 0;
    self->unk_0x44 = 0;
    self->mPos.x = lbl_8053F150;
    self->mPos.y = lbl_8053F150;
    self->mPos.z = lbl_8053F150;
    self->unk_0x54 = 0;
    self->unk_0x56 = 0;
    self->unk_0x58 = 0;
    self->unk_0x5C = lbl_8053F150;
    self->unk_0x60 = lbl_8053F150;
    self->unk_0x64 = 0;

    self->mLayer = layer;
    Vec3f_set(&self->mPos, pos->x, lbl_8053F16C + pos->y, pos->z);

    if (fn_801CD2F8(self->mLayer)) {
        self->mPos.y = lbl_8053F170 + pos->y;
    }

    if (fn_801CD2F8(self->mLayer)) {
        self->unk_0x44 = 1;
        count = 1;
    } else {
        self->unk_0x44 = 2;
        count = 16;
    }

    for (i = 0; i < count; i++) {
        self->mIds[i] = fn_801F9484(fn_801F856C(), 'BGBL', self->mLayer, &self->mPos, 0, -1, -1);
    }
}
