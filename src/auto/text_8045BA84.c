// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_8030C5F0(void* self, Vec3f* pos, u8 arg2, u8 arg3, Vec3f* out);

void fn_8045BA84(Vec3f* pos, Vec3f* out) {
    fn_8030C5F0(lbl_8053AB10->unk_0x24, pos, 1, 1, out);
}
