// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x260 - 0x48];
    /* 0x260 */ s32 unk_0x260; /* speed, in half units */
} UnkActor;

extern const f32 lbl_805425D8; /* 0.0f */
extern const f32 lbl_80542600; /* 0.5f */

static inline void Vec3f_Set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_8035001C(UnkActor* self, u32 direction) {
    switch (direction) {
        case 0:
            Vec3f_Set(&self->mVelocity, lbl_80542600 * self->unk_0x260, lbl_805425D8, lbl_805425D8);
            break;
        case 1:
            Vec3f_Set(&self->mVelocity, lbl_80542600 * -(f32)self->unk_0x260, lbl_805425D8, lbl_805425D8);
            break;
        case 2:
            Vec3f_Set(&self->mVelocity, lbl_805425D8, lbl_80542600 * self->unk_0x260, lbl_805425D8);
            break;
        case 3:
            Vec3f_Set(&self->mVelocity, lbl_805425D8, lbl_80542600 * -(f32)self->unk_0x260, lbl_805425D8);
            break;
        case 4:
            Vec3f_Set(&self->mVelocity, lbl_80542600 * self->unk_0x260, lbl_80542600 * self->unk_0x260, lbl_805425D8);
            break;
        case 5:
            Vec3f_Set(&self->mVelocity, lbl_80542600 * -(f32)self->unk_0x260, lbl_80542600 * self->unk_0x260, lbl_805425D8);
            break;
        case 6:
            Vec3f_Set(&self->mVelocity, lbl_80542600 * self->unk_0x260, lbl_80542600 * -(f32)self->unk_0x260, lbl_805425D8);
            break;
        case 7:
            Vec3f_Set(&self->mVelocity, lbl_80542600 * -(f32)self->unk_0x260, lbl_80542600 * -(f32)self->unk_0x260, lbl_805425D8);
            break;
        default:
            self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_805425D8;
            break;
    }
}
