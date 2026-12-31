/* Functions from 0x8027CB24 to 0x8027CB44, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8027CB24 {
    /* 0x0000 */ u8 pad_0x0[0x10];
    /* 0x0010 */ f32 unk_0x10;
    /* 0x0014 */ u8 pad_0x14[0x436 - 0x14];
    /* 0x0436 */ u8 unk_0x436;
    /* 0x0437 */ u8 pad_0x437[0x1244 - 0x437];
    /* 0x1244 */ s32 unk_0x1244;
} UnkStruct_8027CB24;

extern const f32 lbl_8054028C;

void fn_8027CB24(UnkStruct_8027CB24* self) {
    if (self->unk_0x1244 != 0xF) {
        self->unk_0x10 = lbl_8054028C;
    }
    self->unk_0x436 = 0;
}
