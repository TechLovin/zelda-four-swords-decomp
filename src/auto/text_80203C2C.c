// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80203C2C {
    /* 0x000 */ void* vtable;
    /* the rest is the base class, built by fn_801F5AE0 */
} UnkObject_80203C2C;

extern u8 lbl_8049FD50[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_80203C2C* fn_80203C2C(UnkObject_80203C2C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049FD50;
    return self;
}
