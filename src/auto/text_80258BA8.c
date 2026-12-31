/* Functions from 0x80258BA8 to 0x80258BE8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80258BA8 {
    /* 0x0000 */ u8 pad_0x0[0x10];
    /* 0x0010 */ f32 unk_0x10;
    /* 0x0014 */ u8 pad_0x14[0x444];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 pad_0x459[0x720];
    /* 0x0B79 */ u8 unk_0xB79;
    /* 0x0B7A */ u8 pad_0xB7A[0x25];
    /* 0x0B9F */ u8 unk_0xB9F;
    /* 0x0BA0 */ s32 unk_0xBA0;
    /* 0x0BA4 */ u8 pad_0xBA4[0x660];
    /* 0x1204 */ u8 unk_0x1204;
    /* 0x1205 */ u8 pad_0x1205[0x3F];
    /* 0x1244 */ s32 unk_0x1244;
} UnkStruct_80258BA8;

extern const f32 lbl_805400C4; /* 0.0f */

void fn_80258BA8(UnkStruct_80258BA8* self) {
    self->unk_0x458 = 0;
    self->unk_0xB9F = 0;
    self->unk_0xBA0 = 0;
}

void fn_80258BBC(UnkStruct_80258BA8* self) {
    if (self->unk_0x1244 != 5 && self->unk_0x1244 != 7) {
        self->unk_0x10 = lbl_805400C4;
    }
    self->unk_0xB79 = 0;
    self->unk_0x1204 = 0;
}

