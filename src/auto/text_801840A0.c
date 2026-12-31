// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801840A0 {
    u8 unk_0x0[0x24C];
    s32 unk_0x24C;
} UnkActor_801840A0;

extern const char lbl_80466EC0[];
extern const f32 lbl_8053DF00;

void fn_801F06F0(UnkActor_801840A0* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_801840A0(UnkActor_801840A0* self) {
    fn_801F06F0(self, lbl_80466EC0, self->unk_0x24C + 0x145, lbl_8053DF00, lbl_8053DF00, NULL, 7);
}
