/* Functions from 0x802E7700 to 0x802E7728, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x94[0x230 - 0x94];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u32 unk_0x234;
    /* 0x238 */ u32 unk_0x238;
} UnkActor;

void fn_802E7700(UnkActor* self) {
    self->unk_0x230 = (self->unk_0x90 >> 26) & 1;
    self->unk_0x234 = self->unk_0x90 & 0xFF;
    self->unk_0x238 = (self->unk_0x90 >> 8) & 0xFFF;
}
