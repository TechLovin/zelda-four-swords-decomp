// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkStruct_801BB7F4 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f unk_0x00C;
    /* 0x018 */ u8 unk_0x018[0x230];
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_801BB7F4;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

u8 fn_8030C210(void* self, Vec3f* pos);

void fn_801BB7F4(UnkStruct_801BB7F4* arg0) {
    switch (arg0->unk_0x248) {
        case 5:
            break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
            fn_8030C210(lbl_8053AB10->unk_0x24, &arg0->unk_0x00C);
            break;
    }
}
