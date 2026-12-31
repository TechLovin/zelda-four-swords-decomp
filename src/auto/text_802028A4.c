// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_802028A4 {
    /* 0x000 */ void* vtable;
    /* the rest belongs to the base class, built by fn_801F5AE0 */
} UnkObject_802028A4;

extern u8 lbl_804A0FF8[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_802028A4* fn_802028A4(UnkObject_802028A4* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A0FF8;
    return self;
}
