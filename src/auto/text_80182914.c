// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80182914 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x8];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x14];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
} UnkActor_80182914;

extern const char lbl_80466E90[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053DEC8;    /* 1.0f */

void fn_801F06F0(UnkActor_80182914* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_80182914(UnkActor_80182914* self) {
    s32 index = self->unk_0x254;
    s32 arg6 = -1;

    if ((self->unk_0x230 == 0 || self->unk_0x230 == 1) && self->unk_0x23C == 0) {
        return;
    }
    if (self->unk_0x258 != 0) {
        arg6 = 0;
    }
    if (self->unk_0x25C == 1 && index >= 3) {
        index += 5;
    }
    fn_801F06F0(self, lbl_80466E90, index + 0x158, lbl_8053DEC8, lbl_8053DEC8, NULL, arg6);
}
