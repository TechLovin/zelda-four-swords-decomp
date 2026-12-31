/* Functions from 0x802EF530 to 0x802EF548, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkActor;

void fn_802EF530(UnkActor* self) {
    self->unk_0x230 = self->unk_0x90 & 0x7F;
    self->unk_0x234 = 500;
}
