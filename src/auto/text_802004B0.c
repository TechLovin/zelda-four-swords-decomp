// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_802004B0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
} UnkObject_802004B0;

extern u8 lbl_804AE230[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_802004B0* fn_802004B0(UnkObject_802004B0* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AE230;
    return self;
}
