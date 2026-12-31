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

extern const s32 lbl_80464BBC[11]; // frame each state starts at

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_8011D1B8(void* self, u32 state);

void fn_8011D4D0(void* self) {
    if (fn_8011921C()->unk_0x4 == 0x11) {
        s32 frame = fn_8011921C()->unk_0x8;
        if (frame == lbl_80464BBC[2]) {
            fn_8011D1B8(self, 2);
        } else if (frame == lbl_80464BBC[3]) {
            fn_8011D1B8(self, 3);
        } else if (frame == lbl_80464BBC[4]) {
            fn_8011D1B8(self, 4);
        } else if (frame == lbl_80464BBC[5]) {
            fn_8011D1B8(self, 5);
        } else if (frame == lbl_80464BBC[6]) {
            fn_8011D1B8(self, 6);
        } else if (frame == lbl_80464BBC[7]) {
            fn_8011D1B8(self, 7);
        } else if (frame == lbl_80464BBC[8]) {
            fn_8011D1B8(self, 8);
        } else if (frame == lbl_80464BBC[9]) {
            fn_8011D1B8(self, 9);
        }
    }
}
