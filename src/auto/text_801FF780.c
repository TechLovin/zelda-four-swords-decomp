// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801FF780 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
} UnkClass_801FF780;

extern u8 lbl_804AD278[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkClass_801FF780* fn_801FF780(UnkClass_801FF780* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AD278;
    return self;
}
