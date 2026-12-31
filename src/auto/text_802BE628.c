/* Functions from 0x802BE628 to 0x802BE6D4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_802BE628 {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 params;
    /* 0x094 */ u8 unk_0x94[0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
} UnkStruct_802BE628;

extern const f32 lbl_8046D448[6];

void fn_802BE628(UnkStruct_802BE628* self) {
    self->unk_0x234 = self->params & 0x3FFFF;
    self->unk_0x23C = (self->params >> 19) & 7;
    self->unk_0x240 = (self->params >> 22) & 0x1F;
    self->unk_0x254 = (self->params >> 18) & 1;
    self->unk_0x244 = 0;
    self->unk_0x238 = self->unk_0x234;
    self->unk_0x248 = lbl_8046D448[self->unk_0x23C];
    self->unk_0x24C = 1;
    self->unk_0x250 = 1;
    if (self->unk_0x23C == 4 || self->unk_0x23C == 5) {
        self->unk_0x24C = self->unk_0x238 / 5;
        self->unk_0x250 = self->unk_0x24C;
    }
    self->unk_0x230 = 0;
}
