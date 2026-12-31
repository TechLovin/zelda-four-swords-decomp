// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80203A10 {
    /* 0x0 */ void* vtable;
    /* rest of the base class, built by fn_801F5AE0 */
} UnkObject_80203A10;

extern u8 lbl_804A80A0[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_80203A10* fn_80203A10(UnkObject_80203A10* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A80A0;
    return self;
}
