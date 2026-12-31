/* Functions from 0x801AF7D0 to 0x801AF914, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor801AF7D0 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x8];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x8];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x4];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x10];
    /* 0x278 */ f32 unk_0x278;
    /* 0x27C */ f32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
} UnkActor801AF7D0;

extern const f32 lbl_8053E838;
extern const f32 lbl_8053E84C;
extern const f32 lbl_8053E868;

void fn_801AF7D0(UnkActor801AF7D0* self, s32 state) {
    if (self->unk_0x258 == state) {
        return;
    }
    if ((self->unk_0x258 == 2 && state == 1) || (self->unk_0x258 == 6 && state == 5)) {
        return;
    }

    self->unk_0x258 = state;
    self->unk_0x25C = 0;
    self->unk_0x234 = 0;
    self->unk_0x240 = 0;

    switch (self->unk_0x258) {
    case 0:
        self->unk_0x254 = 0;
        break;
    case 1:
        self->unk_0x254 = 4;
        if (self->unk_0x260 > lbl_8053E838) {
            self->unk_0x278 = lbl_8053E84C;
        } else {
            self->unk_0x278 = lbl_8053E868;
        }
        break;
    case 3:
        self->unk_0x278 = self->unk_0x27C = self->unk_0x280 = lbl_8053E838;
        self->unk_0x254 = 0x18;
        break;
    case 2:
        self->unk_0x254 = 8;
        break;
    case 4:
        self->unk_0x254 = 0xC;
        break;
    case 5:
        self->unk_0x254 = 0x10;
        if (self->unk_0x264 > lbl_8053E838) {
            self->unk_0x27C = lbl_8053E84C;
        } else {
            self->unk_0x27C = lbl_8053E868;
        }
        break;
    case 7:
        self->unk_0x278 = self->unk_0x27C = self->unk_0x280 = lbl_8053E838;
        self->unk_0x254 = 0x1B;
        break;
    case 6:
        self->unk_0x254 = 0x14;
        break;
    }

    self->unk_0x24C = self->unk_0x254;
    self->unk_0x24C += self->unk_0x240;
}
