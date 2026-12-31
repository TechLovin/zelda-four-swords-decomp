// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801B7814 {
    /* 0x000 */ u8 unk_0x0[0x280];
    /* 0x280 */ s32 unk_0x280;
} UnkActor_801B7814;

extern const char lbl_80469168[];
extern const f32 lbl_8053EAF0;

void fn_801F06F0(UnkActor_801B7814* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_801B7814(UnkActor_801B7814* self) {
    fn_801F06F0(self, lbl_80469168, self->unk_0x280 + 0xB5, lbl_8053EAF0, lbl_8053EAF0, NULL, 0);
}
