// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80204040 {
    /* 0x000 */ void* vtable;
    /* the rest belongs to the base class, built by fn_801F5AE0 */
} UnkObject_80204040;

extern u8 lbl_804A9428[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_80204040* fn_80204040(UnkObject_80204040* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A9428;
    return self;
}
