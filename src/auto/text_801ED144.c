// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80216178 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ u8 unk_0x4[0x9C];
    /* 0xA0 */ u8 unk_0xA0;
} UnkStruct_80216178;

typedef struct UnkActor_801ED144 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ u8 unk_0x2B4;
    /* 0x2B6 */ u16 unk_0x2B6;
    /* 0x2B8 */ UnkStruct_80216178 unk_0x2B8;
} UnkActor_801ED144;

extern u8 lbl_804A5630[]; /* vtable */
extern void* lbl_8053AAF8;
extern s32 lbl_8053A160;

void* fn_801D0F40(void* self); /* base class constructor */
s32 fn_80138A30(void* arg0);
void fn_801ED974(u16* arg0); /* sets it to 0 */
UnkStruct_80216178* fn_80216178(UnkStruct_80216178* self);

UnkActor_801ED144* fn_801ED144(UnkActor_801ED144* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A5630;
    self->unk_0x2A8 = fn_80138A30(lbl_8053AAF8);
    self->unk_0x2AC = 0;
    self->unk_0x2B0 = -1;
    self->unk_0x2B4 = 0;
    fn_801ED974(&self->unk_0x2B6);
    fn_80216178(&self->unk_0x2B8);
    lbl_8053A160 = -1;
    return self;
}
