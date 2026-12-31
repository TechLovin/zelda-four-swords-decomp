// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80201D74 {
    /* 0x000 */ void* vtable; /* the rest is the base class, built by fn_801F5AE0 */
} UnkObject_80201D74;

extern u8 lbl_804AC250[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_80201D74* fn_80201D74(UnkObject_80201D74* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AC250;
    return self;
}
