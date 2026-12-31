// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8014DCD4 {
    /* 0x000 */ u8 unk_0x000[0x264];
    /* 0x264 */ s32 unk_0x264;
} UnkActor_8014DCD4;

extern const char lbl_80465D60[];
extern const f32 lbl_8053D1D0;

void fn_801F06F0(UnkActor_8014DCD4* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_8014DCD4(UnkActor_8014DCD4* self) {
    fn_801F06F0(self, lbl_80465D60, self->unk_0x264 + 0x2B, lbl_8053D1D0, lbl_8053D1D0, NULL, 7);
}
