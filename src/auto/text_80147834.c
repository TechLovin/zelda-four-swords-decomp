/* Functions from 0x80147834 to 0x8014792C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_80147834 {
    /* 0x000 */ u8 unk_0x00[0x14];
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x9C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x230 - 0xB4];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
} UnkActor_80147834;

extern const f32 lbl_8053D098;
extern const f32 lbl_8053D09C;
extern const f32 lbl_8053D0A0;
extern const f32 lbl_8053D0A4;
extern const f32 lbl_8053D0A8;

void fn_80147834(UnkActor_80147834* self) {
    self->unk_0x60 = lbl_8053D098;
    self->unk_0x64 = lbl_8053D098;
    self->unk_0x68 = lbl_8053D09C;
    self->unk_0x6C = lbl_8053D09C;
    self->unk_0x80 = lbl_8053D098;
    self->unk_0x84 = lbl_8053D098;
    self->unk_0x88 = lbl_8053D09C;
    self->unk_0x8C = lbl_8053D09C;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x250 = 0;
    self->unk_0x234 = 300;
    self->unk_0x98 = 0;
    self->unk_0x24C = 0;
    self->unk_0x248 = 255;

    if (self->unk_0x90 == 3) {
        self->unk_0x60 = lbl_8053D0A0;
        self->unk_0x64 = lbl_8053D0A0;
        self->unk_0x68 = lbl_8053D0A4;
        self->unk_0x6C = lbl_8053D0A4;
        self->unk_0x80 = lbl_8053D0A0;
        self->unk_0x84 = lbl_8053D0A0;
        self->unk_0x88 = lbl_8053D0A4;
        self->unk_0x8C = lbl_8053D0A4;
    }

    switch (self->unk_0x90) {
        case 5:
            self->unk_0x234 = 10000;
            self->unk_0x23C = 300;
            /* fallthrough */
        case 1:
            self->unk_0xB0 = 6;
            break;
        case 2:
            self->unk_0x238 = 3;
            self->unk_0x14 = lbl_8053D0A8;
            self->unk_0xB0 = 7;
            break;
    }

    self->unk_0x230 = 0;
}
