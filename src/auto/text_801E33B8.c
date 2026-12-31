// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* See fn_801E31C0, its destructor. */
typedef struct UnkActor_801E33B8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
} UnkActor_801E33B8;

extern u8 lbl_804A5370[]; /* vtable */
void* fn_801D0F40(void* self); /* base class constructor */

UnkActor_801E33B8* fn_801E33B8(UnkActor_801E33B8* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A5370;
    return self;
}
