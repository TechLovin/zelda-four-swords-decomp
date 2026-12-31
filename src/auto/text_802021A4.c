// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_802021A4 {
    /* 0x000 */ void* vtable;
    /* the rest of the base class, built by fn_801F5AE0, follows */
} UnkObject_802021A4;

extern void* lbl_804A9968[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_802021A4* fn_802021A4(UnkObject_802021A4* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A9968;
    return self;
}
