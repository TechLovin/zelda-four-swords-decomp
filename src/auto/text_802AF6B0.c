/* Functions from 0x802AF6B0 to 0x802AF7EC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x0[0x90];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 pad_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
} UnkActor;

void fn_802AF6B0(UnkActor* self) {
    self->unk_0x230--;
    if (self->unk_0x230 == 0) {
        if (self->unk_0x238 == 2) {
            self->unk_0x11C = 0;
            return;
        }
        self->unk_0x230 = 2;
        self->unk_0x234++;
        if (self->unk_0x238 == 4) {
            self->unk_0x230 = 4;
            if (self->unk_0x234 >= 7) {
                self->unk_0x11C = 0;
            }
        } else if (self->unk_0x234 >= 4 && self->unk_0x238 == 6) {
            self->unk_0x11C = 0;
        } else if (self->unk_0x234 >= 8) {
            if (self->unk_0x238 == 1) {
                self->unk_0x240++;
                if (self->unk_0x240 >= 8) {
                    self->unk_0x11C = 0;
                } else {
                    self->unk_0x234 = 0;
                }
            } else {
                self->unk_0x11C = 0;
            }
        }
    }
}

void fn_802AF78C(UnkActor* self) {
    self->unk_0x238 = self->unk_0x90 & 0x3F;
    self->unk_0x23C = (self->unk_0x90 >> 7) & 0x1F;
    self->unk_0x234 = 0;
    if (self->unk_0x238 == 2) {
        self->unk_0x230 = 10;
    } else if (self->unk_0x238 == 4) {
        self->unk_0x230 = 4;
    } else {
        self->unk_0x230 = 2;
    }
    self->unk_0x240 = 0;
}

