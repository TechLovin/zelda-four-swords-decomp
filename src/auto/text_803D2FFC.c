/* Functions from 0x803D2FFC to 0x803D3060, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x0[0x24D];
    /* 0x24D */ u8 unk_0x24D;
} UnkStruct_80529DEC;

typedef struct UnkStruct_803D2FFC {
    /* 0x0000 */ u8 unk_0x0[0x54];
    /* 0x0054 */ s32 unk_0x54;
    /* 0x0058 */ u8 unk_0x58[0x7C - 0x58];
    /* 0x007C */ s32 mTimer;
    /* 0x0080 */ u8 unk_0x80[0x216C - 0x80];
    /* 0x216C */ u8 unk_0x216C;
    /* 0x216D */ u8 unk_0x216D;
    /* 0x216E */ u8 unk_0x216E[0x2177 - 0x216E];
    /* 0x2177 */ u8 unk_0x2177;
} UnkStruct_803D2FFC;

extern UnkStruct_80529DEC lbl_80529DEC;

void fn_803D2FFC(UnkStruct_803D2FFC* self) {
    if (self->mTimer > 0) {
        self->mTimer--;
    }

    if (self->mTimer == 0) {
        if (lbl_80529DEC.unk_0x24D != 0) {
            self->unk_0x216D = 0x19;
            self->unk_0x216C = 4;
        } else {
            self->unk_0x54 = 0x82;
            self->unk_0x2177 = 0;
            self->unk_0x216D = 3;
        }
    }
}
