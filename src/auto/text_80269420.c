/* Functions from 0x80269420 to 0x8026947C, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkStruct_80269420_4 {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ Vec3f unk_0x8;
} UnkStruct_80269420_4;

typedef struct UnkStruct_80269420 {
    /* 0x00 */ u8 unk_0x0[0x4];
    /* 0x04 */ UnkStruct_80269420_4* unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x98 - 0x8];
    /* 0x98 */ u8 unk_0x98;
} UnkStruct_80269420;

extern const Vec3f lbl_8046BA88[];

void fn_80269420(UnkStruct_80269420* self) {
    self->unk_0x98 = 1;
}
