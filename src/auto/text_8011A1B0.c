// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_8011A1B0 {
    /* 0x000 */ u8 pad_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
} UnkActor_8011A1B0;

void fn_801F5938(void);
#pragma exceptions on
void fn_8011A1B0(UnkActor_8011A1B0* self) {
    fn_801F5938();
    self->unk_0x230 = self->unk_0x90 & 0x1F;
}
