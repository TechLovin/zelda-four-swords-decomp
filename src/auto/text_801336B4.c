// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801336B4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ u8 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x38]; /* constructed by fn_801D267C */
    /* 0x288 */ s32 unk_0x288;
} UnkObject_801336B4;

extern u8 lbl_8049EB8C[]; /* vtable */

void* fn_8010E074(void* self); /* base class constructor */
void* fn_801D267C(void* self);

UnkObject_801336B4* fn_801336B4(UnkObject_801336B4* self) {
    fn_8010E074(self);
    self->vtable = lbl_8049EB8C;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = -1;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    fn_801D267C(self->unk_0x250);
    self->unk_0x288 = 0;
    return self;
}
