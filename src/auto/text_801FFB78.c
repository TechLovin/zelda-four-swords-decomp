// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_801FFB78 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
} UnkClass_801FFB78;

extern void* lbl_804AE574[];   /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */

/* Constructor; fn_80373138 is the destructor. */
UnkClass_801FFB78* fn_801FFB78(UnkClass_801FFB78* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804AE574;
    return self;
}
