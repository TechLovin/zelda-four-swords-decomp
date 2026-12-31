// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8028BA5C {
    /* 0x000 */ u8 pad_0x0[0x234];
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 pad_0x235[0xB];
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 pad_0x248[0x8];
    /* 0x250 */ u8 unk_0x250; // TRUE when fn_80303750 is false for all four players
} UnkActor_8028BA5C;

extern const f32 lbl_805404C0;
extern const f32 lbl_805404CC;

u8 fn_8028B850(UnkActor_8028BA5C* self);
u8 fn_80303750(s32 player);

void fn_8028BA5C(UnkActor_8028BA5C* self) {
    s32 i;

    self->unk_0x250 = TRUE;
    for (i = 0; i < 4; i++) {
        if (fn_80303750(i)) {
            self->unk_0x250 = FALSE;
            break;
        }
    }

    if (self->unk_0x250 == TRUE) {
        self->unk_0x234 = fn_8028B850(self);
    }

    self->unk_0x240 = self->unk_0x234 == 1 ? lbl_805404CC : lbl_805404C0;
    self->unk_0x244 = self->unk_0x234 == 1 ? 110 : 0;
}
