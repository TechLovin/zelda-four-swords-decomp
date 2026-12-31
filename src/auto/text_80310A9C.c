/* Functions from 0x80310A9C to 0x80310BC4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x234];
} UnkStruct_80529DEC; // size 0x354

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80310A9C {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x20];
    /* 0x090 */ u32 unk_0x90; // spawn parameters
    /* 0x094 */ u8 unk_0x94[0x19C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u32 unk_0x264;
    /* 0x268 */ u32 unk_0x268;
    /* 0x26C */ u32 unk_0x26C;
    /* 0x270 */ u32 unk_0x270;
    /* 0x274 */ u32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ u8 unk_0x288;
} UnkStruct_80310A9C;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80541790;
extern const f32 lbl_80541794;

void fn_80310A9C(UnkStruct_80310A9C* self) {
    self->unk_0x60 = lbl_80541790;
    self->unk_0x64 = lbl_80541790;
    self->unk_0x68 = lbl_80541794;
    self->unk_0x6C = lbl_80541794;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x248 = -1;
    self->unk_0x264 = self->unk_0x90 >> 31;
    if (self->unk_0x264 != 0) {
        self->unk_0x260 = 300;
    } else {
        self->unk_0x260 = 100;
    }
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = -1;
    self->unk_0x258 = -1;
    self->unk_0x26C = self->unk_0x90 & 0xF;
    self->unk_0x270 = self->unk_0x26C + ((self->unk_0x90 >> 4) & 0xF);
    self->unk_0x274 = self->unk_0x270 + ((self->unk_0x90 >> 8) & 0xF);
    self->unk_0x25C = -1;
    self->unk_0x268 = (self->unk_0x90 >> 24) & 0xF;
    self->unk_0x278 = 0;
    self->unk_0x27C = 0;
    self->unk_0x280 = 0;
    self->unk_0x284 = 0;
    if (lbl_8053AAF8->unk_0x7F != 0 && lbl_80529DEC.unk_0x118 == 1 && lbl_80529DEC.unk_0x11C == 1) {
        self->unk_0x288 = TRUE;
    } else {
        self->unk_0x288 = FALSE;
    }
    self->unk_0x238 = 2;
    self->unk_0x23C = 20;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
}
