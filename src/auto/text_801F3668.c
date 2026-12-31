// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801F3668 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x11C - 0x8];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C; // flag index, -1 if none
    /* 0x170 */ u8 unk_0x170[0x1A8 - 0x170];
    /* 0x1A8 */ u8 unk_0x1A8;
} UnkStruct_801F3668;

void* fn_802D6A9C(void);
void fn_802D766C(void* self, u8 arg1, s32 arg2);
void fn_802D7704(void* self, s32 index, u8 arg2, s32 arg3);

void fn_801F3668(UnkStruct_801F3668* self) {
    s32 index;

    self->unk_0x11C = 0;
    index = self->unk_0x16C;
    if (index != -1) {
        fn_802D7704(fn_802D6A9C(), index, self->unk_0x1A8, self->unk_0x4);
    } else {
        fn_802D766C(fn_802D6A9C(), self->unk_0x1A8, self->unk_0x4);
    }
}
