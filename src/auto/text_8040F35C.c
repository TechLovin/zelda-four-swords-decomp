// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8040F35C {
    /* 0x000 */ u8 unk_0x0[0x11C];
    /* 0x11C */ void* unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x350 - 0x120];
    /* 0x350 */ s32 unk_0x350;
} UnkStruct_8040F35C;

extern const f32 lbl_80543898; /* 0.0f */
extern const f32 lbl_805438A0;

u8 fn_80402940(void* self, s16 frames, u8 mode, f32 start, f32 end);

void fn_8040F35C(UnkStruct_8040F35C* self) {
    if (fn_80402940(self->unk_0x11C, 20, 0, lbl_805438A0, lbl_80543898)) {
        self->unk_0x350 = 11;
    }
}
