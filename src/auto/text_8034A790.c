// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkActor;

void fn_801F3668(UnkActor* self);

void fn_8034A790(UnkActor* self) {
    if (self->unk_0x230 <= 0 && self->unk_0x234 == 0) {
        self->unk_0x234++;
        self->unk_0x230 = 2;
    } else if (self->unk_0x230 <= 0 && self->unk_0x234 == 1) {
        fn_801F3668(self);
        return;
    }
    self->unk_0x230--;
}
