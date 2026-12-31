// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct UnkActor_8010DCDC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C];
    /* 0x230 */ u8 unk_0x230[0x28]; /* constructed by fn_801D267C */
} UnkActor_8010DCDC;


extern u8 lbl_804ACCC0[]; /* vtable */
void* fn_801F5AE0(void* self); /* base constructor */
void* fn_801EB950(void* self);
UnkActor_8010DCDC* fn_8020009C(UnkActor_8010DCDC* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_804ACCC0;
    fn_801EB950(self->unk_0x230);
    return self;
}
