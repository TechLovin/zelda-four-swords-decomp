/* Functions from 0x802708D0 to 0x802708E8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0xCFC];
    /* 0xCFC */ u8 unk_0xCFC;
    /* 0xCFD */ u8 pad_0xCFD[0xD2D - 0xCFD];
    /* 0xD2D */ u8 unk_0xD2D;
    /* 0xD2E */ u8 pad_0xD2E[0xD30 - 0xD2E];
    /* 0xD30 */ s32 unk_0xD30;
} UnkActor;

void fn_802708D0(UnkActor* self) {
    self->unk_0xD2D = 1;
    self->unk_0xD30 = 0;
    self->unk_0xCFC = 0;
}
