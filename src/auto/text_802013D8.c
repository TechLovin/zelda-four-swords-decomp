// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_802013D8 {
    /* 0x000 */ void* vtable;
    /* base class members follow, built by fn_801F5AE0 */
} UnkObject_802013D8;

extern u8 lbl_804AC708[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_802013D8* fn_802013D8(UnkObject_802013D8* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AC708;
    return self;
}
