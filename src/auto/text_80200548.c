// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80200548 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
} UnkObject_80200548;

extern u8 lbl_804AA2D8[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */

UnkObject_80200548* fn_80200548(UnkObject_80200548* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AA2D8;
    return self;
}
