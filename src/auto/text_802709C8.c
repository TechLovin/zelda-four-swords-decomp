// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802709C8 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ void* unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x304];
    /* 0x30C */ f32 unk_0x30C[2];
    /* 0x314 */ u8 unk_0x314[0xA0];
    /* 0x3B4 */ s32 unk_0x3B4;
} UnkStruct_802709C8;

extern void* lbl_8053AC98;

void fn_802A20F0(void* self, f32* pos, void* arg2, s32 arg3, s32 arg4, s32 arg5);

void fn_802709C8(UnkStruct_802709C8* self) {
    fn_802A20F0(lbl_8053AC98, self->unk_0x30C, self->unk_0x4, self->unk_0x3B4, 0, 1);
}
