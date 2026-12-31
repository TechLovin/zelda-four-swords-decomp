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

extern const s32 lbl_804649A4[12]; // frame each state starts at

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80115F9C(void* self, u32 state);

void fn_801162E0(void* self) {
    if (fn_8011921C()->unk_0x4 == 2) {
        s32 frame = fn_8011921C()->unk_0x8;
        if (frame == lbl_804649A4[1]) {
            fn_80115F9C(self, 1);
        } else if (frame == lbl_804649A4[2]) {
            fn_80115F9C(self, 2);
        } else if (frame == lbl_804649A4[3]) {
            fn_80115F9C(self, 3);
        } else if (frame == lbl_804649A4[4]) {
            fn_80115F9C(self, 4);
        } else if (frame == lbl_804649A4[5]) {
            fn_80115F9C(self, 5);
        } else if (frame == lbl_804649A4[6]) {
            fn_80115F9C(self, 6);
        } else if (frame == lbl_804649A4[7]) {
            fn_80115F9C(self, 7);
        } else if (frame == lbl_804649A4[8]) {
            fn_80115F9C(self, 8);
        } else if (frame == lbl_804649A4[9]) {
            fn_80115F9C(self, 9);
        } else if (frame == lbl_804649A4[10]) {
            fn_80115F9C(self, 10);
        } else if (frame == lbl_804649A4[11]) {
            fn_80115F9C(self, 11);
        }
    }
}
