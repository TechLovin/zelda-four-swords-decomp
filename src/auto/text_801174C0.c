// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8; // frame counter
} UnkClass_8011921C;

extern const s32 lbl_80464A7C[13]; // frame each state starts at

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80117074(void* self, u32 state);

void fn_801174C0(void* self) {
    if (fn_8011921C()->unk_0x4 == 2) {
        s32 frame = fn_8011921C()->unk_0x8;
        if (frame == lbl_80464A7C[2]) {
            fn_80117074(self, 2);
        } else if (frame == lbl_80464A7C[3]) {
            fn_80117074(self, 3);
        } else if (frame == lbl_80464A7C[4]) {
            fn_80117074(self, 4);
        } else if (frame == lbl_80464A7C[5]) {
            fn_80117074(self, 5);
        } else if (frame == lbl_80464A7C[7]) {
            fn_80117074(self, 7);
        } else if (frame == lbl_80464A7C[8]) {
            fn_80117074(self, 8);
        } else if (frame == lbl_80464A7C[9]) {
            fn_80117074(self, 9);
        } else if (frame == lbl_80464A7C[11]) {
            fn_80117074(self, 11);
        } else if (frame == lbl_80464A7C[12]) {
            fn_80117074(self, 12);
        }
    }
}
