// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80213BA0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
} UnkClass_80213BA0;

extern u8 lbl_804A6340[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */

/* Constructor. See fn_80212E3C, its destructor. */
UnkClass_80213BA0* fn_80213BA0(UnkClass_80213BA0* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A6340;
    return self;
}
