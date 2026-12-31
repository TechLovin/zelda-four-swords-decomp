// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80202700 {
    /* 0x000 */ void* vtable; /* rest of the base class is built by fn_801F5AE0 */
} UnkObject_80202700;

extern u8 lbl_804A9020[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_80202700* fn_80202700(UnkObject_80202700* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A9020;
    return self;
}
