// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_8017EAB4 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x14];
    /* 0x3C */ Vec3f unk_0x3C;
    /* 0x48 */ u8 unk_0x48[0x74];
    /* 0xBC */ u8 unk_0xBC;
    /* 0xBD */ u8 unk_0xBD;
    /* 0xBE */ u8 unk_0xBE;
    /* 0xBF */ u8 unk_0xBF[0x35];
    /* 0xF4 */ u32 unk_0xF4;
} UnkStruct_8017EAB4;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x7];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;


void fn_8017EAB4(UnkStruct_8017EAB4* self) {
    self->unk_0xF4 |= 1;
    self->unk_0x24 = 1;
}

void fn_8017EACC(UnkStruct_8017EAB4* self, u8 arg1, u8 arg2, u8 arg3) {
    self->unk_0xBC = arg1;
    self->unk_0xBD = arg2;
    self->unk_0xBE = arg3;
}

void fn_8017EADC(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_8017EAF8(UnkStruct_8017EAB4* self, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&self->unk_0x3C.x = xy;
    self->unk_0x3C.z = z;
}

void fn_8017EB0C(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

BOOL fn_8017EB1C(f32 arg0) {
    UnkStruct_8053AB10_30* obj = lbl_8053AB10->unk_0x30;

    if (obj->unk_0x284 == 0) {
        obj->unk_0x284 = 1;
        obj->unk_0x28C = arg0;
    }
    return FALSE;
}

