// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_8020203C {
    /* 0x000 */ void* vtable; /* the rest is the base class, built by fn_801F5AE0 */
} UnkObject_8020203C;

extern u8 lbl_804A9A70[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_8020203C* fn_8020203C(UnkObject_8020203C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A9A70;
    return self;
}
