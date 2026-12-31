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

typedef struct UnkActor_8012C638 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x218];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x28];
    /* 0x25C */ Vec3f unk_0x25C[6];
    /* 0x2A4 */ s32 unk_0x2A4[6];
    /* 0x2BC */ u8 unk_0x2BC[0x4];
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ u8 unk_0x2C4[0xF4];
    /* 0x3B8 */ Vec3f unk_0x3B8[4];
    /* 0x3E8 */ s32 unk_0x3E8;
    /* 0x3EC */ s32 unk_0x3EC;
} UnkActor_8012C638;

extern const char lbl_804650E0[];
extern f32 lbl_8053CB90;

void fn_801F06F0(UnkActor_8012C638* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
u8 fn_80230188(s32 player);
void fn_80230498(s32 index, Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

void fn_8012C638(UnkActor_8012C638* self) {
    Vec3f pos;
    s32 i;

    Vec3f_copy(&pos, &self->mPos);
    for (i = 0; i < 6; i++) {
        Vec3f_copy(&self->mPos, &self->unk_0x25C[i]);
        fn_801F06F0(self, lbl_804650E0, self->unk_0x2A4[i] + self->unk_0x2C0, lbl_8053CB90, lbl_8053CB90, NULL, 7);
    }
    if (self->unk_0x230 > 0) {
        for (i = 0; i < 4; i++) {
            if (fn_80230188(i)) {
                fn_80230498(i, &self->unk_0x3B8[i], self->unk_0x3E8 + self->unk_0x3EC, 0xFF, -0x80, -0x80, 1);
            }
        }
    }
    Vec3f_copy(&self->mPos, &pos);
}
