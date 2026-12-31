/* Functions from 0x80270948 to 0x802709C8, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_80270948 {
    /* 0x0000 */ u8 pad_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 pad_0x14[0xD10 - 0x14];
    /* 0x0D10 */ Vec3f unk_0xD10;
    /* 0x0D1C */ u8 pad_0xD1C[0x10];
    /* 0x0D2C */ u8 unk_0xD2C; // 0xD10 is set
    /* 0x0D2D */ u8 pad_0xD2D[0x1240 - 0xD2D];
    /* 0x1240 */ s32 unk_0x1240; // state
    /* 0x1244 */ s32 unk_0x1244;
} UnkActor_80270948;

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline u8 isState33Or34(UnkActor_80270948* self) {
    if (self->unk_0x1244 == 0x33 || self->unk_0x1240 == 0x33 || self->unk_0x1240 == 0x34) {
        return TRUE;
    }
    return FALSE;
}

void fn_80270948(UnkActor_80270948* self, const Vec3f* pos) {
    if (isState33Or34(self) && self->unk_0xD2C != 1) {
        if (pos == NULL) {
            Vec3f_copy(&self->unk_0xD10, &self->mPos);
        } else {
            Vec3f_copy(&self->unk_0xD10, pos);
        }
        self->unk_0xD2C = 1;
    }
}
