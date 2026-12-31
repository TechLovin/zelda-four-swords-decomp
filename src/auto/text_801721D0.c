// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801721D0 {
    /* 0x000 */ u8 unk_0x0[0x24C];
    /* 0x24C */ s32 unk_0x24C;
} UnkActor_801721D0;

extern const char lbl_804667F0[]; // "enemy_gc_sob.bin"
extern const f32 lbl_8053DA90;    // 1.0f

void fn_801F06F0(UnkActor_801721D0* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_801721D0(UnkActor_801721D0* self) {
    fn_801F06F0(self, lbl_804667F0, self->unk_0x24C + 0x99, lbl_8053DA90, lbl_8053DA90, NULL, 0);
}
