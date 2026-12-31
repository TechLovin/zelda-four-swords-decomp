// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_8020346C {
    /* 0x000 */ void* vtable;
    /* base class members follow, built by fn_801F5AE0 */
} UnkObject_8020346C;

extern u8 lbl_804AF4C0[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_8020346C* fn_8020346C(UnkObject_8020346C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AF4C0;
    return self;
}
