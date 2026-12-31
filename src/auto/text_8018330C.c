/* Functions from 0x8018330C to 0x80183320, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8053AB10_2C {
    /* 0x00 */ u8 pad_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_8018330C(s32* arg0) {
    *arg0 = lbl_8053AB10->unk_0x2C->unk_0x04;
}
