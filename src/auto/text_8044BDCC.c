/* Functions from 0x8044BDCC to 0x8044BE04, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkClass_8053AF30 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ u8 unk_0x14;
    /* 0x15 */ u8 unk_0x15;
    /* 0x16 */ u8 unk_0x16;
} UnkClass_8053AF30;

extern u8 lbl_804B1D10[]; /* vtable */
extern UnkClass_8053AF30* lbl_8053AF30;

UnkClass_8053AF30* fn_8044BDCC(UnkClass_8053AF30* self) {
    self->vtable = lbl_804B1D10;
    lbl_8053AF30 = self;
    self->unk_0x4 = 0;
    self->unk_0x8 = 0;
    self->unk_0xC = 0;
    self->unk_0x10 = 0;
    self->unk_0x14 = 0;
    self->unk_0x15 = 0xFF;
    self->unk_0x16 = 0;
    return self;
}
