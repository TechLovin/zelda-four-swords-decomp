/* Functions from 0x8030BDF8 to 0x8030BE34, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkClass_804AA8D8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x280];
    /* 0x284 */ u8 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ u8 unk_0x290[0x20];
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
    /* 0x2B8 */ s16 unk_0x2B8;
    /* 0x2BA */ s16 unk_0x2BA;
    /* 0x2BC */ u8 unk_0x2BC;
} UnkClass_804AA8D8; /* size = 0x2C0 or more */

extern u8 lbl_804AA8D8[]; /* vtable */

UnkClass_804AA8D8* fn_8030BDF8(UnkClass_804AA8D8* self) {
    self->vtable = lbl_804AA8D8;
    self->unk_0x28C = 0;
    self->unk_0x2B4 = -1;
    self->unk_0x2B0 = -1;
    self->unk_0x288 = -1;
    self->unk_0x2B8 = 0;
    self->unk_0x2BA = 0;
    self->unk_0x2BC = 0xFF;
    self->unk_0x284 = 0;
    return self;
}
