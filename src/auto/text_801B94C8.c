// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801B94C8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4];
    /* 0x2A8 */ s32 unk_0x2A8;
} UnkStruct_801B94C8;

extern void* lbl_804A3B10[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */

UnkStruct_801B94C8* fn_801B94C8(UnkStruct_801B94C8* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A3B10;
    self->unk_0x2A8 = 0;
    return self;
}
