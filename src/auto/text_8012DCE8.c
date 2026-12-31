/* Functions from 0x8012DCE8 to 0x8012DD4C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x094[0x1A0];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 pad_0x238[4];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
} UnkActor;

void fn_8012DCE8(UnkActor* self) {
    self->unk_0x23C = self->unk_0x90 & 0x7F;
    self->unk_0x23C *= 10;
    if (self->unk_0x23C <= 0) {
        self->unk_0x23C = 120;
    }
    self->unk_0x234 = (self->unk_0x90 >> 7) & 0x1F;
    if (self->unk_0x234 >= 4) {
        self->unk_0x234 = 0;
    }
    self->unk_0x240 = self->unk_0x234;
    self->unk_0x244 = (self->unk_0x90 >> 22) & 0x1F;
}
