// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80208BE0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x33C]; /* includes the base class, built by fn_80207AC0 */
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ u8 unk_0x344;
    /* 0x345 */ u8 unk_0x345;
    /* 0x346 */ s16 unk_0x346;
    /* 0x348 */ s16 unk_0x348;
    /* 0x34A */ u8 unk_0x34A;
} UnkActor_80208BE0;

extern u8 lbl_804A5BD8[]; /* vtable */

void* fn_80207AC0(void* self); /* base constructor */

UnkActor_80208BE0* fn_80208BE0(UnkActor_80208BE0* self) {
    fn_80207AC0(self);
    self->vtable = lbl_804A5BD8;
    self->unk_0x340 = 0;
    self->unk_0x344 = 0;
    self->unk_0x345 = 0;
    self->unk_0x346 = 0;
    self->unk_0x348 = 0;
    self->unk_0x34A = 0;
    return self;
}
