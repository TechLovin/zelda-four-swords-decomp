// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_802028E0 {
    /* 0x000 */ void* vtable; /* rest of the base class is built by fn_801F5AE0 */
} UnkObject_802028E0;

extern u8 lbl_804A8F74[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_802028E0* fn_802028E0(UnkObject_802028E0* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A8F74;
    return self;
}
