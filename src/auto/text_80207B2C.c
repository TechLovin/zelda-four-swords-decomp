/* Functions from 0x80207B2C to 0x80207B60, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80207B2C {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ u8 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20;
} UnkStruct_80207B2C;

extern const f32 lbl_8053F8D0;

void fn_80207B2C(UnkStruct_80207B2C* arg0) {
    arg0->unk_0x0 = -1;
    arg0->unk_0x4 = 0;
    arg0->unk_0x8 = -1;
    arg0->unk_0xC = 0;
    arg0->unk_0x10 = lbl_8053F8D0;
    arg0->unk_0x14 = lbl_8053F8D0;
    arg0->unk_0x18 = lbl_8053F8D0;
    arg0->unk_0x1C = 0;
    arg0->unk_0x20 = 0;
}
