// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_802017A8 {
    /* 0x0 */ void* vtable;
    /* the rest of the base class, built by fn_801F5AE0, follows */
} UnkObject_802017A8;

extern u8 lbl_804A9C78[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_802017A8* fn_802017A8(UnkObject_802017A8* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A9C78;
    return self;
}
