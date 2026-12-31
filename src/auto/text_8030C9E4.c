// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkRect {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} UnkRect;

typedef struct UnkStruct_804AA8E8 {
    /* 0x00 */ u8 pad_0x00[0x24];
} UnkStruct_804AA8E8; // size 0x24

typedef struct UnkStruct_8053AB10_20 {
    /* 0x0000 */ u8 pad_0x0000[0x235C];
    /* 0x235C */ u8 unk_0x235C;
    /* 0x235D */ u8 unk_0x235D;
    /* 0x235E */ u8 unk_0x235E;
    /* 0x235F */ u8 unk_0x235F;
    /* 0x2360 */ u8 unk_0x2360;
    /* 0x2361 */ u8 unk_0x2361;
    /* 0x2362 */ u8 unk_0x2362;
    /* 0x2363 */ u8 unk_0x2363;
    /* 0x2364 */ u8 pad_0x2364[0x4];
    /* 0x2368 */ Vec3f unk_0x2368;
    /* 0x2374 */ Vec3f unk_0x2374;
} UnkStruct_8053AB10_20;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8030C9E4 {
    /* 0x000 */ u8 pad_0x000[0x174];
    /* 0x174 */ s32 unk_0x174;
    /* 0x178 */ u8 pad_0x178[0x190 - 0x178];
    /* 0x190 */ UnkRect unk_0x190;
    /* 0x1A0 */ UnkRect unk_0x1A0;
    /* 0x1B0 */ f32 unk_0x1B0;
    /* 0x1B4 */ u8 pad_0x1B4[0x1D4 - 0x1B4];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 pad_0x1DC[0x1E8 - 0x1DC];
    /* 0x1E8 */ u8 unk_0x1E8;
    /* 0x1EC */ s32 unk_0x1EC;
    /* 0x1F0 */ u8 pad_0x1F0[0x7F5 - 0x1F0];
    /* 0x7F5 */ u8 unk_0x7F5;
} UnkStruct_8030C9E4;

extern UnkStruct_804AA8E8 lbl_804AA8E8[];
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805416C8;
extern const f32 lbl_805416EC;

void fn_8030CD18(UnkStruct_8030C9E4* self, const UnkRect* bounds, const UnkStruct_804AA8E8* params, UnkRect* arg3, UnkRect* arg4, f32* arg5);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)src;
    f32 z = src->z;

    *(__vec2x32float__*)dst = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}
