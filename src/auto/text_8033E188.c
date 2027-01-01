// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkActor_8033E188 UnkActor_8033E188;

typedef struct UnkActorVtbl_8033E188 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ void (*unk_0x30)(UnkActor_8033E188* self, s32 arg1, s32 arg2);
} UnkActorVtbl_8033E188;

struct UnkActor_8033E188 {
    /* 0x000 */ UnkActorVtbl_8033E188* mVtbl;
    /* 0x004 */ u8 unk_0x004[0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkBox unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ UnkBox unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB8 - 0x94];
    /* 0x0B8 */ s32 unk_0x0B8;
    /* 0x0BC */ u8 unk_0x0BC[0x16C - 0xBC];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x1A4 - 0x170];
    /* 0x1A4 */ s32 unk_0x1A4;
    /* 0x1A8 */ u8 unk_0x1A8[0x230 - 0x1A8];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ Vec3f unk_0x238; /* start position */
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 mType;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u8 unk_0x264;
    /* 0x265 */ u8 unk_0x265;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270;
    /* 0x271 */ u8 unk_0x271;
    /* 0x272 */ u8 unk_0x272;
};

extern s32 lbl_804ABC80[][4];
extern const f32 lbl_805421B0;
extern const f32 lbl_805421C4;
extern const f32 lbl_805421EC;
extern const f32 lbl_805421F0;
extern const f32 lbl_805421F4;
extern const f32 lbl_805421F8;
extern const f32 lbl_805421FC;
extern const f32 lbl_80542200;
extern const f32 lbl_80542204;
extern const f32 lbl_80542208;

u8 fn_8028D4DC(Vec3f* pos, s32 distance, s32 index);

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void Vec3f_add(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(__vec2x32float__*)&dst->x + *(const __vec2x32float__*)&src->x;
    dst->z += src->z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}
