/* Functions from 0x8043CEA0 to 0x8043CF40, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8043CEA0_40 {
    /* 0x00 */ u8 unk_0x0[0x22];
    /* 0x22 */ s16 unk_0x22;
} UnkStruct_8043CEA0_40;

typedef struct UnkStruct_8043CEA0 {
    /* 0x000 */ u8 unk_0x0[0x40];
    /* 0x040 */ UnkStruct_8043CEA0_40* unk_0x40[12];
    /* 0x070 */ u8 unk_0x70[0x94];
    /* 0x104 */ s16 unk_0x104; // timer
    /* 0x106 */ u8 unk_0x106[0x5];
    /* 0x10B */ u8 unk_0x10B;
} UnkStruct_8043CEA0;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
