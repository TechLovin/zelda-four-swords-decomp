// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80201F8C {
    /* 0x000 */ void* vtable;
    /* the rest of the base class, built by fn_801F5AE0, follows */
} UnkObject_80201F8C;

extern void* lbl_804AC010[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_80201F8C* fn_80201F8C(UnkObject_80201F8C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AC010;
    return self;
}
