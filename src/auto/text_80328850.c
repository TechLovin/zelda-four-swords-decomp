// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80328850 {
    /* 0x000 */ u8 unk_0x0[0x23C];
    /* 0x23C */ s32 unk_0x23C;
} UnkActor_80328850;

extern const s32 lbl_804718E8[7];
extern const char lbl_80471904[];
extern const f32 lbl_80541CB8;

void fn_801F06F0(UnkActor_80328850* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_80328850(UnkActor_80328850* self) {
    fn_801F06F0(self, lbl_80471904, lbl_804718E8[self->unk_0x23C] + 0x12F, lbl_80541CB8, lbl_80541CB8, NULL, 0);
}
