// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8026F998 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 unk_0x4;
} UnkStruct_8026F998;

extern u8 lbl_804A71A8[0xC]; /* vtable */

void dtor_80084580(void* ptr);

UnkStruct_8026F998* fn_8026F998(UnkStruct_8026F998* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A71A8;
        self->unk_0x4 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
