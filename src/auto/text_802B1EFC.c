/* Functions from 0x802B1EFC to 0x802B1F28, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkClass_8053ACA8 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u8 unk_0x4;
    /* 0x5 */ u8 unk_0x5;
    /* 0x6 */ u8 unk_0x6;
    /* 0x7 */ u8 unk_0x7;
} UnkClass_8053ACA8;

extern u8 lbl_804A8578[]; /* vtable */
extern UnkClass_8053ACA8* lbl_8053ACA8;

UnkClass_8053ACA8* fn_802B1EFC(UnkClass_8053ACA8* self) {
    self->vtable = lbl_804A8578;
    lbl_8053ACA8 = self;
    self->unk_0x4 = 0;
    self->unk_0x5 = 0;
    self->unk_0x6 = 0;
    self->unk_0x7 = 0xFF;
    return self;
}
