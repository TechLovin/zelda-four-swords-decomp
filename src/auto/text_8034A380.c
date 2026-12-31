/* Functions from 0x8034A380 to 0x8034A3E8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8034A380 {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 unk_0x90; /* packed parameters */
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240[14];
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ u8 unk_0x27C[0x280 - 0x27C];
    /* 0x280 */ s16 unk_0x280;
    /* 0x282 */ u8 unk_0x282;
} UnkStruct_8034A380;

void fn_8034A380(UnkStruct_8034A380* self) {
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = -1;
    self->unk_0x23C = -1;
    self->unk_0x278 = self->unk_0x90 & 0xF;
    self->unk_0x280 = 0;
    self->unk_0x282 = 0;
    self->unk_0x240[0] = -1;
    self->unk_0x240[1] = -1;
    self->unk_0x240[2] = -1;
    self->unk_0x240[3] = -1;
    self->unk_0x240[4] = -1;
    self->unk_0x240[5] = -1;
    self->unk_0x240[6] = -1;
    self->unk_0x240[7] = -1;
    self->unk_0x240[8] = -1;
    self->unk_0x240[9] = -1;
    self->unk_0x240[10] = -1;
    self->unk_0x240[11] = -1;
    self->unk_0x240[12] = -1;
    self->unk_0x240[13] = -1;
}
