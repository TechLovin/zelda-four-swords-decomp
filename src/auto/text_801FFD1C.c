// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801FFD1C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
} UnkObject_801FFD1C;

extern void* lbl_804AE7D8[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_801FFD1C* fn_801FFD1C(UnkObject_801FFD1C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AE7D8;
    return self;
}
