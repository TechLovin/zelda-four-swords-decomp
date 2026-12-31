// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_80310F50 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
} UnkStruct_80310F50;

extern void* lbl_8053AC98;

void fn_802A3884(void* self, Vec3f* pos, s32 arg2, s32 arg3, u16 arg4);

void fn_80310F50(UnkStruct_80310F50* self, s32 arg1, s32 arg2, s32 arg3) {
    fn_802A3884(lbl_8053AC98, &self->mPos, 0, self->unk_0x4, 0x30);
    self->unk_0x234 = arg1;
    self->unk_0x238 = arg2;
    self->unk_0x23C = arg3;
    self->unk_0x230 = 1;
}
