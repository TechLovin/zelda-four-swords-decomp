// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801FF870 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
} UnkObject_801FF870;

extern u8 lbl_804AE8F4[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkObject_801FF870* fn_801FF870(UnkObject_801FF870* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AE8F4;
    return self;
}
