/* Functions from 0x803373B0 to 0x8033742C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0x90];
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 pad_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230; /* frames until unk_0x234 toggles */
    /* 0x234 */ s32 unk_0x234; /* 0 or 1 */
} UnkActor;

void fn_803373B0(UnkActor* self) {
    self->unk_0x230--;
    if (self->unk_0x230 <= 0) {
        if ((self->unk_0x90 & 0xF) == 0) {
            self->unk_0x234++;
            self->unk_0x234 &= 1;
        }
        self->unk_0x230 = 10;
    }
}

void fn_803373F8(UnkActor* self) {
    self->unk_0x108 = 10000;
    self->unk_0x234 = 0;
    self->unk_0x230 = 10;
    if ((self->unk_0x90 & 0xF) == 2) {
        self->unk_0x234 = 1;
    }
}

