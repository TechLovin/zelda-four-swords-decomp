// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_80310E48 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkStruct_80310E48;

extern void* lbl_8053AC98;

void fn_802A3948(void* self, Vec3f* pos, s32 arg2, s32 arg3, u16 arg4);

void fn_80310E48(UnkStruct_80310E48* self) {
    fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->unk_0x4, 0x10);
    self->unk_0x234 = -1;
    self->unk_0x230 = 0;
}
