// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80213FE4 {
    /* 0x000 */ void* vtable;
    /* base class members follow, built by fn_801D0F40 */
} UnkObject_80213FE4;

extern u8 lbl_804A6400[]; /* vtable */
void* fn_801D0F40(void* self); /* base constructor */

/* Constructor. */
UnkObject_80213FE4* fn_80213FE4(UnkObject_80213FE4* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A6400;
    return self;
}
