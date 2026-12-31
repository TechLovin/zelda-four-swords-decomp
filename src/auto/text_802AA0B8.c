/* Functions from 0x802AA0B8 to 0x802AA140, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0x90];
    /* 0x090 */ u32 unk_0x90; // parameters, 5 bits each
    /* 0x094 */ u8 pad_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 pad_0x238[0x244 - 0x238];
    /* 0x244 */ s32 unk_0x244[4];
} UnkActor;

extern const s32 lbl_8046C850[4]; // parameter shifts: 22, 17, 12, 7

void fn_802AA0B8(UnkActor* self) {
    s32 i;

    self->unk_0x234 = self->unk_0x90 & 0x1F;
    if (self->unk_0x234 != 5) {
        self->unk_0x230 = 0;
    } else {
        self->unk_0x230 = 7;
    }
    for (i = 0; i < 4; i++) {
        self->unk_0x244[i] = (self->unk_0x90 >> lbl_8046C850[i]) & 0x1F;
    }
}
