// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80183544 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x20];
    /* 0x254 */ s32 unk_0x254;
} UnkActor_80183544;

extern const char lbl_80466EA8[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053DEE0;    /* 1.0f */

void fn_801F06F0(UnkActor_80183544* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_80183544(UnkActor_80183544* self) {
    if (self->unk_0x230 == 0 || self->unk_0x230 == 1) {
        return;
    }
    fn_801F06F0(self, lbl_80466EA8, self->unk_0x254 + 0x155, lbl_8053DEE0, lbl_8053DEE0, NULL, -1);
}
