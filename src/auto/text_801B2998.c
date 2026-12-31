// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801B2998 {
    /* 0x000 */ u8 unk_0x0[0x308];
    /* 0x308 */ s32 unk_0x308;
    /* 0x30C */ u8 unk_0x30C[0x14];
    /* 0x320 */ s32 unk_0x320;
} UnkActor_801B2998;

extern const char lbl_804690E0[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_8053E930;    /* 1.0f */

void fn_801F06F0(UnkActor_801B2998* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

void fn_801B2998(UnkActor_801B2998* self) {
    if (self->unk_0x308 == 0 || (self->unk_0x308 & 2)) {
        fn_801F06F0(self, lbl_804690E0, self->unk_0x320 + 0x9B, lbl_8053E930, lbl_8053E930, NULL, 7);
    }
}
