/* Functions from 0x803D6D00 to 0x803D6D3C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803D6D00 {
    u8 pad_0x0[0x230];
    /* 0x230 */ s32 mState;
    u8 pad_0x234[0x240 - 0x234];
    /* 0x240 */ u8 unk_0x240; // 0xFF: none
} UnkStruct_803D6D00;

typedef struct UnkClass_8053AED0 {
    u8 pad_0x0[0x256];
    /* 0x256 */ u8 unk_0x256;
} UnkClass_8053AED0;

typedef struct UnkStruct_8053ADC8 {
    u8 pad_0x0[0x20];
    /* 0x20 */ u8 unk_0x20;
    /* 0x21 */ u8 unk_0x21;
} UnkStruct_8053ADC8;

extern UnkClass_8053AED0* lbl_8053AED0;
extern UnkStruct_8053ADC8* lbl_8053ADC8;

void fn_803D6D00(UnkStruct_803D6D00* self) {
    if (self->unk_0x240 != 0xFF) {
        lbl_8053AED0->unk_0x256 = self->unk_0x240;
    }
    if (self->mState == 6) {
        lbl_8053ADC8->unk_0x20 = 1;
        lbl_8053ADC8->unk_0x21 = 3;
    }
}
