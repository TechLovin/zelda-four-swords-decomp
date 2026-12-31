/* Functions from 0x802C96E0 to 0x802C9720, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
} UnkActor;

void fn_802C96E0(UnkActor* self) {
    self->unk_0x234 = (self->unk_0x90 >> 22) & 0x1F;
    self->unk_0x23C = self->unk_0x90 & 0xFFF;
    self->unk_0x240 = 0;
    if (self->unk_0x23C == 0) {
        self->unk_0x230 = 2;
    } else {
        self->unk_0x230 = 0;
    }
}
