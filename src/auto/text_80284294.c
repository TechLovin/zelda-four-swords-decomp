// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x3FC];
    /* 0x03FC */ u8 unk_0x3FC; /* frame counter */
    /* 0x03FD */ u8 unk_0x3FD[0xC8C - 0x3FD];
    /* 0x0C8C */ f32 unk_0xC8C;
    /* 0x0C90 */ u8 unk_0xC90[0x124D - 0xC90];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

extern const f32 lbl_8054037C;
extern const f32 lbl_805403A4;

u8 fn_80251AEC(UnkActor* self, s32 state); /* requests a state change */
void fn_80268B3C(UnkActor* self);

void fn_80284294(UnkActor* self) {
    if (self->unk_0x3FC < 10) {
        self->unk_0xC8C = lbl_805403A4 * (10 - self->unk_0x3FC) + lbl_8054037C;
    } else {
        self->unk_0xC8C = lbl_8054037C;
        self->unk_0x124D = 0;
        fn_80251AEC(self, 0);
    }
    self->unk_0x3FC++;
    fn_80268B3C(self);
}
