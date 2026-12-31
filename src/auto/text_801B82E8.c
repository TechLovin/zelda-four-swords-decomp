// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_801B82E8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x10C - 0x48];
    /* 0x10C */ s32 unk_0x10C;
    /* 0x110 */ u8 unk_0x110[0x230 - 0x110];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x2A8 - 0x234];
    /* 0x2A8 */ s32 unk_0x2A8;
} UnkActor_801B82E8;

extern const f32 lbl_8053EB20; /* 0.0f */
extern f32 lbl_8053EB28; /* 1.5f, read again in each pass: not const */
extern const f32 lbl_8053EB2C; /* 4.5f */

void fn_801F4F28(void* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, Vec3f* pos, s32 params);

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

void fn_801B82E8(UnkActor_801B82E8* self) {
    if ((self->unk_0x230 & 0x2000) && (self->unk_0x230 & 0x4000) && self->unk_0x10C >= 0 && self->unk_0x10C < 4 &&
        self->unk_0x10C == self->unk_0x2A8) {
        f32 negSpeedX = -lbl_8053EB28;
        s32 i;

        for (i = 0; i < 2; i++) {
            s32 id = fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer, &self->mPos, 2);

            if (id >= 0) {
                UnkActor_801B82E8* rupee = fn_801F666C(fn_801F856C(), id);

                if (rupee != NULL) {
                    Vec3f vec;
                    f32 speedX = lbl_8053EB28;

                    if (i != 0) {
                        speedX = negSpeedX;
                    }
                    Vec3f_set(&vec, speedX, lbl_8053EB20, lbl_8053EB2C);
                    Vec3f_copy(&rupee->unk_0x03C, &vec);
                }
            }
        }
    }
    fn_801F4F28(self);
}
