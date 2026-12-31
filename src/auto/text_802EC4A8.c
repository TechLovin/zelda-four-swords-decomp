/* Functions from 0x802EC4A8 to 0x802EC518, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u32 unk_0x250;
} UnkActor;

/* Actor ids as four characters ('STAL', 'KETH', 'SLR1', ...). */
extern const u32 lbl_8046F398[];

void fn_802EC4A8(UnkActor* self) {
    self->unk_0x234 = self->unk_0x90 & 0x7F;
    self->unk_0x250 = lbl_8046F398[self->unk_0x234];
    self->unk_0x238 = (self->unk_0x90 >> 7) & 0x1FF;
    self->unk_0x23C = (self->unk_0x90 >> 16) & 0xF;
    self->unk_0x240 = (self->unk_0x90 >> 20) & 0xF;
    self->unk_0x244 = (self->unk_0x90 >> 24) & 1;
    self->unk_0x248 = self->unk_0x23C;
    self->unk_0x24C = 1;
    self->unk_0x230 = 0;
}
