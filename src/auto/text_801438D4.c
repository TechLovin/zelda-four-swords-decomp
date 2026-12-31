// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801438D4 {
    u8 unk_0x0[0x240];
    s32 unk_0x240;
} UnkActor_801438D4;

extern const char lbl_80465B68[];
extern const f32 lbl_8053CFA8;

void fn_801F06F0(UnkActor_801438D4* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_801438D4(UnkActor_801438D4* self) {
    fn_801F06F0(self, lbl_80465B68, self->unk_0x240 + 0x1A, lbl_8053CFA8, lbl_8053CFA8, NULL, 0);
}
