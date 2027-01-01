// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8011BDEC {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ s32 unk_0x234;
} UnkActor_8011BDEC;

typedef struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8; // frame
} UnkClass_8011921C;

extern const s32 lbl_80464AF8[]; // frames at which the states start

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_8011B878(UnkActor_8011BDEC* self, u32 state);

void fn_8011BDEC(UnkActor_8011BDEC* self) {
    s32 frame = fn_8011921C()->unk_0x8;

    switch (self->unk_0x234) {
    case 0:
        if (frame == lbl_80464AF8[1]) {
            fn_8011B878(self, 1);
        } else if (frame == lbl_80464AF8[2]) {
            fn_8011B878(self, 2);
        } else if (frame == lbl_80464AF8[3]) {
            fn_8011B878(self, 3);
        } else if (frame == lbl_80464AF8[4]) {
            fn_8011B878(self, 4);
        } else if (frame == lbl_80464AF8[6]) {
            fn_8011B878(self, 6);
        } else if (frame == lbl_80464AF8[7]) {
            fn_8011B878(self, 7);
        } else if (frame == lbl_80464AF8[8]) {
            fn_8011B878(self, 8);
        } else if (frame == lbl_80464AF8[9]) {
            fn_8011B878(self, 9);
        } else if (frame == lbl_80464AF8[10]) {
            fn_8011B878(self, 10);
        } else if (frame == lbl_80464AF8[11]) {
            fn_8011B878(self, 11);
        } else if (frame == lbl_80464AF8[12]) {
            fn_8011B878(self, 12);
        }
        break;
    case 1:
        if (fn_8011921C()->unk_0x4 == 0x11) {
            if (frame == lbl_80464AF8[14]) {
                fn_8011B878(self, 14);
            } else if (frame == lbl_80464AF8[15]) {
                fn_8011B878(self, 15);
            } else if (frame == lbl_80464AF8[16]) {
                fn_8011B878(self, 16);
            } else if (frame == lbl_80464AF8[17]) {
                fn_8011B878(self, 17);
            } else if (frame == lbl_80464AF8[18]) {
                fn_8011B878(self, 18);
            } else if (frame == lbl_80464AF8[19]) {
                fn_8011B878(self, 19);
            } else if (frame == lbl_80464AF8[20]) {
                fn_8011B878(self, 20);
            }
        } else if (fn_8011921C()->unk_0x4 == 2) {
            if (frame == lbl_80464AF8[27]) {
                fn_8011B878(self, 27);
            } else if (frame == lbl_80464AF8[28]) {
                fn_8011B878(self, 28);
            } else if (frame == lbl_80464AF8[29]) {
                fn_8011B878(self, 29);
            } else if (frame == lbl_80464AF8[31]) {
                fn_8011B878(self, 31);
            } else if (frame == lbl_80464AF8[32]) {
                fn_8011B878(self, 32);
            } else if (frame == lbl_80464AF8[33]) {
                fn_8011B878(self, 33);
            }
        }
        break;
    case 2:
        break;
    }
}
