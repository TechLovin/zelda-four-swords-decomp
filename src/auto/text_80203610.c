// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80203610 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
} UnkObject_80203610;

extern u8 lbl_804AF428[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor. */
UnkObject_80203610* fn_80203610(UnkObject_80203610* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AF428;
    return self;
}
