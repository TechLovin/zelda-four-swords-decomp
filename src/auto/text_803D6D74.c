/* Functions from 0x803D6D74 to 0x803D6DC0, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803D6D74 {
    /* 0x000 */ u8 unk_0x000[0x11F];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x230 - 0x120];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241;
    /* 0x242 */ u8 unk_0x242;
    /* 0x243 */ u8 unk_0x243;
    /* 0x244 */ u8 unk_0x244;
} UnkStruct_803D6D74;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x1A8];
    /* 0x1A8 */ s32 unk_0x1A8;
} UnkStruct_80529DEC;

extern UnkStruct_80529DEC lbl_80529DEC;

void fn_803D6D74(UnkStruct_803D6D74* self) {
    self->unk_0x230 = 0;
    self->unk_0x234 = -1;
    self->unk_0x23C = 0x82;
    self->unk_0x238 = 0;
    self->unk_0x240 = 0xFF;
    self->unk_0x244 = 0;
    self->unk_0x243 = 0;
    self->unk_0x242 = 0;
    self->unk_0x241 = 0;
    self->unk_0x11F = 1;
    lbl_80529DEC.unk_0x1A8 = -1;
}
