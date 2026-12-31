// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80207B2C {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ u8 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20;
} UnkStruct_80207B2C; /* size 0x24 */

typedef struct UnkActor_80207AC0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ u8 unk_0x2A8;
    /* 0x2A9 */ u8 unk_0x2A9;
    /* 0x2AA */ u8 unk_0x2AA;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ UnkStruct_80207B2C unk_0x2B0[4];
} UnkActor_80207AC0;

extern u8 lbl_804A5B28[]; /* vtable */

void* fn_801D0F40(void* self); /* base class constructor */
void fn_80207B2C(UnkStruct_80207B2C* arg0);
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */

UnkActor_80207AC0* fn_80207AC0(UnkActor_80207AC0* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A5B28;
    self->unk_0x2A8 = 0;
    self->unk_0x2A9 = 0;
    self->unk_0x2AA = 0;
    self->unk_0x2AC = 0;
    fn_80066FFC(self->unk_0x2B0, fn_80207B2C, NULL, sizeof(UnkStruct_80207B2C), 4);
    return self;
}
