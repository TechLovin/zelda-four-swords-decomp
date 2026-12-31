/* Functions from 0x8039FB28 to 0x8039FB6C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_8039FB28 {
    /* 0x000 */ u8 unk_0x000[0x1AA];
    /* 0x1AA */ u8 unk_0x1AA;
} UnkActor_8039FB28;

typedef struct UnkStruct_8039FB28 {
    /* 0x000 */ u8 unk_0x000[0x2C0];
    /* 0x2C0 */ s8* unk_0x2C0;
    /* 0x2C4 */ u8 unk_0x2C4[0xC];
    /* 0x2D0 */ s32 unk_0x2D0;
    /* 0x2D4 */ u8 unk_0x2D4[0x4];
    /* 0x2D8 */ UnkActor_8039FB28* unk_0x2D8;
} UnkStruct_8039FB28;

void fn_8039FB28(UnkStruct_8039FB28* self) {
    if (self->unk_0x2D8->unk_0x1AA != 0) {
        self->unk_0x2C0[self->unk_0x2D0++] = -1;
        self->unk_0x2C0[self->unk_0x2D0++] = -2;
    }
}
