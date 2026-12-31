// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8011EBF0 {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x4];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x4];
    /* 0x244 */ s32 unk_0x244[4];
} UnkActor_8011EBF0;

void fn_801F3668(UnkActor_8011EBF0* self);

void fn_8011EBF0(UnkActor_8011EBF0* self) {
    s32 i;
    u8 isEmpty = TRUE;

    self->unk_0x23C = self->mParams & 0x3F;
    self->unk_0x23C *= 10;
    self->unk_0x234 = (self->mParams >> 6) & 1;
    self->unk_0x244[0] = (self->mParams >> 7) & 0x1F;
    self->unk_0x244[1] = (self->mParams >> 12) & 0x1F;
    self->unk_0x244[2] = (self->mParams >> 17) & 0x1F;
    self->unk_0x244[3] = (self->mParams >> 22) & 0x1F;
    for (i = 0; i < 4; i++) {
        if (self->unk_0x244[i] != 0) {
            isEmpty = FALSE;
            break;
        }
    }
    if (isEmpty) {
        self->unk_0x230 = 2;
        fn_801F3668(self);
    }
}
