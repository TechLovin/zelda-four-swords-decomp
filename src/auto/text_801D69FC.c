// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801D69FC_Inner {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkStruct_801D69FC_Inner;

typedef struct UnkStruct_801D69FC {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ UnkStruct_801D69FC_Inner unk_0x10;
} UnkStruct_801D69FC;

extern u8 lbl_8049CC34[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */

UnkStruct_801D69FC* dtor_801D69FC(UnkStruct_801D69FC* self, s16 shouldDelete) {
    if (self != NULL) {
        if (&self->unk_0x10 != NULL && &self->unk_0x10.vtable != NULL) {
            self->unk_0x10.vtable = lbl_8049CC34;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
