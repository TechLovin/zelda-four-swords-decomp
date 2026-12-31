// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkMember_801B7784 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* vtable;
} UnkMember_801B7784;

typedef struct UnkObject_801B7784 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ UnkMember_801B7784 unk_0x270;
} UnkObject_801B7784;

extern u8 lbl_804A54C0[]; /* vtable */
void* fn_801D0F40(void* self); /* base class constructor */

/* Constructor; fn_801E7BF4 is the destructor. */
UnkObject_801B7784* fn_801E7DBC(UnkObject_801B7784* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A54C0;
    return self;
}
