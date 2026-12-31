// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80202D40 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x298]; /* base class, built by fn_801F5AE0 */
    /* 0x29C */ u8 unk_0x29C;
} UnkClass_80202D40;

extern void* lbl_8049C718[];

void* fn_801F5AE0(void* self);

UnkClass_80202D40* fn_80202D40(UnkClass_80202D40* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049C718;
    self->unk_0x29C = 0;
    return self;
}
