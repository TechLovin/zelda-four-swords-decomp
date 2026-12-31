// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801FF744 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
} UnkClass_801FF744;

extern u8 lbl_804AA800[];      /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

UnkClass_801FF744* fn_801FF744(UnkClass_801FF744* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AA800;
    return self;
}
