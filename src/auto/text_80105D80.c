// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* The member object of several actors (see fn_801080E8, fn_802025C8). */
typedef struct UnkStruct_80105D80 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkStruct_80105D80;

extern u8 lbl_8049CC34[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */

UnkStruct_80105D80* dtor_80105D80(UnkStruct_80105D80* self, s16 shouldDelete) {
    if (self != NULL) {
        if (&self->vtable != NULL) {
            self->vtable = lbl_8049CC34;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
