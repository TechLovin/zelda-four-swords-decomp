// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801087F4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x28]; /* constructed by fn_801D267C */
} UnkActor_801087F4;

extern u8 lbl_8049CD48[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_801D267C(void* self);

UnkActor_801087F4* fn_801087F4(UnkActor_801087F4* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049CD48;
    self->unk_0x230 = 0;
    self->unk_0x234 = -1;
    fn_801D267C(self->unk_0x238);
    return self;
}
