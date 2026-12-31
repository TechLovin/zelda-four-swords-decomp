// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_802023CC {
    /* 0x000 */ void* vtable;
    /* base class members follow, built by fn_801F5AE0 */
} UnkObject_802023CC;

extern u8 lbl_804A7960[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_802023CC* fn_802023CC(UnkObject_802023CC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A7960;
    return self;
}
