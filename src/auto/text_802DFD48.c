// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_802DFD48 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230;
} UnkActor_802DFD48;

extern const char lbl_8046E9C0[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_80541188;    /* 1.0f */

void fn_801F06F0(UnkActor_802DFD48* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_802DFD48(UnkActor_802DFD48* self) {
    if (self->unk_0x230 >= 2) {
        fn_801F06F0(self, lbl_8046E9C0, 0x16D, lbl_80541188, lbl_80541188, NULL, 7);
    }
}
