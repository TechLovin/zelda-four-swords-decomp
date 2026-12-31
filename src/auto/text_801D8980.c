// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x10];
    /* 0x010 */ f32 unk_0x10;
    /* 0x014 */ u8 unk_0x14[0x2C];
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ u8 unk_0x44[0x28C];
    /* 0x2D0 */ f32 unk_0x2D0;
} UnkActor;

extern const f32 lbl_8053F1CC; /* 0.0f */

void fn_801CE694(UnkActor* self);

void fn_801D8980(UnkActor* self) {
    if (self->unk_0x10 > self->unk_0x2D0) {
        self->unk_0x10 = self->unk_0x2D0;
        self->unk_0x40 = lbl_8053F1CC;
    }
    fn_801CE694(self);
}
