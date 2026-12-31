/* Functions from 0x80441778 to 0x804417A4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80441778 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
    /* 0xC */ s16 unk_0xC;
    /* 0xE */ u8 unk_0xE;
    /* 0xF */ u8 unk_0xF;
} UnkStruct_80441778;

extern u8 lbl_804B19E0[];

void fn_80441778(UnkStruct_80441778* self) {
    self->vtable = lbl_804B19E0;
    self->unk_0xC = 0;
    self->unk_0xE = 0;
    self->unk_0xF = 0;
    self->unk_0x4 = -1;
    self->unk_0x8 = 0;
}
