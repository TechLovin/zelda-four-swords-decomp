/* Functions from 0x80103100 to 0x80103124, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
} UnkActor;

void fn_80103100(UnkActor* self) {
    self->unk_0x238 = (self->unk_0x90 >> 16) & 0xFF;
    self->unk_0x23C = (self->unk_0x90 >> 8) & 0xFF;
    self->unk_0x230 = 0;
}
