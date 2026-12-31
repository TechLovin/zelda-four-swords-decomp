/* Functions from 0x8037B374 to 0x8037B3E0, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8037B374 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f unk_0xC;
    /* 0x018 */ u8 unk_0x18[0x21C];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0xC];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x27];
    /* 0x273 */ u8 unk_0x273;
} UnkStruct_8037B374;

extern const u8 lbl_8053A20C[2];

void fn_8037B374(UnkStruct_8037B374* __restrict self, const Vec3f* __restrict pos, s32 time) {
    self->unk_0xC.x = pos->x;
    self->unk_0xC.y = pos->y;
    self->unk_0xC.z = pos->z;
    self->unk_0x248 = time / 3;
    self->unk_0x273 = 1;
}

void fn_8037B3A8(UnkStruct_8037B374* self) {
    if (self->unk_0x234 <= 0) {
        self->unk_0x238++;
        self->unk_0x238 &= 1;
        self->unk_0x234 = lbl_8053A20C[self->unk_0x238];
    }
}
