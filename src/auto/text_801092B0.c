// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801092B0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C];  /* base class, built by fn_801F5AE0 */
    /* 0x230 */ u8 unk_0x230[0x28]; /* constructed by fn_801D267C */
    /* 0x258 */ u8 unk_0x258[0x10];
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
} UnkActor_801092B0;

extern u8 lbl_8049CDC0[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_801D267C(void* self);

UnkActor_801092B0* fn_801092B0(UnkActor_801092B0* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049CDC0;
    fn_801D267C(self->unk_0x230);
    self->unk_0x268 = 8;
    self->unk_0x26C = 0;
    self->unk_0x270 = -1;
    self->unk_0x274 = 0;
    return self;
}
