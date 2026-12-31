// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_8012C334 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x184];
    /* 0x3B8 */ Vec3f unk_0x3B8[4];
    /* 0x3E8 */ s32 unk_0x3E8;
    /* 0x3EC */ s32 unk_0x3EC;
    /* 0x3F0 */ s32 unk_0x3F0;
    /* 0x3F4 */ f32 unk_0x3F4;
    /* 0x3F8 */ f32 unk_0x3F8;
} UnkActor_8012C334;

extern Vec3f lbl_804BD790[4];
extern s8 lbl_8053AAB0; // lbl_804BD790 is initialised
extern const f32 lbl_8053CB68;
extern const f32 lbl_8053CB8C;
extern const f32 lbl_8053CBF0;
extern const f32 lbl_8053CBF4;

u8 fn_8012A5EC(UnkActor_8012C334* self);
u8 fn_802300EC(s32 player);
u8 fn_80230188(s32 player);
void fn_80230498(s32 index, Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_8023077C(void);
void fn_8023EE28(s32 index);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline void Vec3f_assign(Vec3f* dst, f32 x, f32 y, f32 z) {
    Vec3f pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    Vec3f_copy(dst, &pos);
}

void fn_8012C334(UnkActor_8012C334* self) {
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        if (fn_80230188(i)) {
            return;
        }
        if (!fn_802300EC(i)) {
            return;
        }
    }
    if (!lbl_8053AAB0) {
        f32 x = self->unk_0x3F8;
        f32 y = lbl_8053CBF0 + (lbl_8053CB68 + self->unk_0x3F4);

        Vec3f_assign(&lbl_804BD790[0], x - lbl_8053CBF0, y, lbl_8053CB8C);
        Vec3f_assign(&lbl_804BD790[1], x - lbl_8053CBF4, y, lbl_8053CB8C);
        Vec3f_assign(&lbl_804BD790[2], lbl_8053CBF4 + x, y, lbl_8053CB8C);
        Vec3f_assign(&lbl_804BD790[3], lbl_8053CBF0 + x, y, lbl_8053CB8C);
        lbl_8053AAB0 = TRUE;
    }
    for (i = 0; i < 4; i++) {
        Vec3f_copy(&self->unk_0x3B8[i], &lbl_804BD790[i]);
        fn_8023EE28(i);
    }
    fn_8023077C();
    self->unk_0x3E8 = 0x18;
    self->unk_0x3EC = 0;
    self->unk_0x3F0 = 6;
    for (j = 0; j < 4; j++) {
        fn_80230498(j, &self->unk_0x3B8[j], self->unk_0x3E8 + self->unk_0x3EC, 0xFF, -0x80, -0x80, 1);
    }
    self->unk_0x230++;
    fn_8012A5EC(self);
}
