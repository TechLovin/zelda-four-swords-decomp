// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80220378 {
    /* 0x000 */ void** vtable;
    /* 0x004 */ u8 unk_0x004[0x2A8];
    /* 0x2AC */ s32 unk_0x2AC;
} UnkClass_80220378;

extern void* lbl_804A6828[]; /* vtable */

void* fn_801D30B8(void* self); /* base class constructor */

UnkClass_80220378* fn_80220378(UnkClass_80220378* self) {
    fn_801D30B8(self);
    self->vtable = lbl_804A6828;
    self->unk_0x2AC = 0;
    return self;
}
