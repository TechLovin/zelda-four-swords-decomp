/* Functions from 0x802EC894 to 0x802EC8B0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
} UnkActor;

void fn_802EC894(UnkActor* self) {
    self->unk_0x234 = self->unk_0x90 & 0xFFF;
    self->unk_0x238 = 0;
    self->unk_0x230 = 0;
}
