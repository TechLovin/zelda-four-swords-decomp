// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801FF9CC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
} UnkObject_801FF9CC;

extern u8 lbl_804AA6A0[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor; fn_802F3B74 is the first function in the vtable. */
UnkObject_801FF9CC* fn_801FF9CC(UnkObject_801FF9CC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AA6A0;
    return self;
}
