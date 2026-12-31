// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* Same class as in text_8030BDF8.c (its constructor). */
typedef struct UnkClass_804AA8D8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x280];
    /* 0x284 */ u8 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
    /* 0x2A4 */ s32 unk_0x2A4;
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
    /* 0x2B8 */ s16 unk_0x2B8;
    /* 0x2BA */ s16 unk_0x2BA;
    /* 0x2BC */ u8 unk_0x2BC;
} UnkClass_804AA8D8; /* size = 0x2C0 or more */

s32 fn_8023DE58(s32 player);
void fn_8030B97C(UnkClass_804AA8D8* self);
s32 fn_8030B570(UnkClass_804AA8D8* self, s32* x, s32* y);

void fn_8030BD3C(UnkClass_804AA8D8* self, s32 player) {
    self->unk_0x288 = player;
    if (self->unk_0x2B0 < 0) {
        self->unk_0x2B0 = self->unk_0x288;
    }
    self->unk_0x28C = fn_8023DE58(player);
    fn_8030B97C(self);
    self->unk_0x2B4 = fn_8030B570(self, &self->unk_0x290, &self->unk_0x294);
    self->unk_0x298 = 0;
    self->unk_0x29C = 0;
}
