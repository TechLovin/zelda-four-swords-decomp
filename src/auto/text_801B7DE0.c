// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801B7784 {
    /* 0x000 */ void* vtable;
} UnkObject_801B7784; /* destructor: fn_801B7784 */

extern u8 lbl_804A3A68[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */

UnkObject_801B7784* fn_801B7DE0(UnkObject_801B7784* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A3A68;
    return self;
}
