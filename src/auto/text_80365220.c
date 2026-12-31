/* Functions from 0x80365220 to 0x80365274, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80365220 {
    /* 0x000 */ u8 unk_0x000[0x10];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x224];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0xC];
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_80365220;

extern const f32 lbl_80542BD4; /* 0.03f */

void fn_80365220(UnkStruct_80365220* self) {
    if (self->unk_0x248 == 0) {
        self->unk_0x248 = 0x40;
        self->unk_0x238++;
    }

    if (!(self->unk_0x238 & 1)) {
        self->unk_0x010 += lbl_80542BD4;
    } else {
        self->unk_0x010 -= lbl_80542BD4;
    }
}
