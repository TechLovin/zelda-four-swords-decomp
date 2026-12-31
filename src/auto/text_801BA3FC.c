// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801BA3FC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
} UnkStruct_801BA3FC;

extern u8 lbl_804A3BF8[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */

/* Constructor; the destructor is fn_801B9730. */
UnkStruct_801BA3FC* fn_801BA3FC(UnkStruct_801BA3FC* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A3BF8;
    return self;
}
