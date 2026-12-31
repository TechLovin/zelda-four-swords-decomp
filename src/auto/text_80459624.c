// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_80459624_3C {
    /* 0x00 */ u8 unk_0x00[0x54];
    /* 0x54 */ Mtx unk_0x54[1];
} UnkStruct_80459624_3C;

typedef struct UnkStruct_80459624 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ u8 unk_0x14[0x28];
    /* 0x3C */ UnkStruct_80459624_3C* unk_0x3C;
} UnkStruct_80459624;

void fn_800468C4(const Mtx src, Mtx dst); /* PSMTXCopy */

void fn_80459624(UnkStruct_80459624* self, Vec3f* pos, Mtx mtx, s32 index) {
    self->unk_0x08 = pos->x;
    self->unk_0x0C = pos->z;
    self->unk_0x10 = pos->y;
    fn_800468C4(mtx, self->unk_0x3C->unk_0x54[index]);
}
