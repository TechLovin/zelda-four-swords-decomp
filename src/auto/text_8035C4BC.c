// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8035C4BC {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ Vec3f unk_0x23C;
    /* 0x248 */ Vec3f unk_0x248;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x260 - 0x258];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278[8];
    /* 0x298 */ s32 unk_0x298[8];
    /* 0x2B8 */ s32 unk_0x2B8[4];
} UnkStruct_8035C4BC;

extern const f32 lbl_805428D4; // 0.0f
extern const f32 lbl_805428E8;
extern const f32 lbl_80542904; // 1280.0f
extern const f32 lbl_80542908;
extern const f32 lbl_8054290C;

void fn_80119998(void* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void* fn_80119DD0(void);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

// dst = a + b
static inline void Vec3f_sum(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    Vec3f sum;

    Vec3f_copy(&sum, a);
    Vec3f_add(&sum, b);
    Vec3f_copy(dst, &sum);
}

void fn_8035C4BC(UnkStruct_8035C4BC* self) {
    Vec3f offset1;
    Vec3f sum1;
    Vec3f offset2;
    Vec3f sum2;
    s32 i;

    self->mPos.x = lbl_80542904;
    self->mPos.y = lbl_80542908;
    Vec3f_set(&offset1, lbl_805428D4, lbl_805428D4, lbl_805428D4);
    Vec3f_sum(&sum1, &self->mPos, &offset1);
    Vec3f_copy(&self->unk_0x23C, &sum1);
    self->unk_0x254 = lbl_805428E8;
    Vec3f_set(&offset2, lbl_805428D4, lbl_8054290C, lbl_805428D4);
    Vec3f_sum(&sum2, &self->mPos, &offset2);
    Vec3f_copy(&self->unk_0x248, &sum2);
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x260 = 0;
    self->unk_0x264 = 0;
    self->unk_0x268 = 0;
    self->unk_0x26C = 0;
    self->unk_0x238 = 0;
    for (i = 0; i < 8; i++) {
        self->unk_0x278[i] = -1;
    }
    for (i = 0; i < 12; i++) {
        self->unk_0x298[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        self->unk_0x298[i] = 0;
    }
    fn_80119998(fn_80119DD0(), 150, 0, 0, 0, 0, 20, 0);
    self->unk_0x270 = -1;
    self->unk_0x274 = 0;
}
