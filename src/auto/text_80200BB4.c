// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80200BB4 {
    /* 0x0 */ void* vtable;
} UnkClass_80200BB4;

extern u8 lbl_804A5958[];
extern u8 lbl_804AD858[];

void* fn_801F5AE0(void* self);

UnkClass_80200BB4* fn_80200BB4(UnkClass_80200BB4* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804A5958;
    self->vtable = lbl_804AD858;
    return self;
}
