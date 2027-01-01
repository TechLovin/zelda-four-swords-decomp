// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801334CC {
    /* 0x000 */ u8 unk_0x000[0x238];
    /* 0x238 */ s32 unk_0x238;
} UnkActor_801334CC;

typedef struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8; // frame
} UnkClass_8011921C;

extern const s32 lbl_80465204[27]; // frames at which the states start

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80132454(UnkActor_801334CC* self, s32 state);

void fn_80132B10(UnkActor_801334CC* self) {
    s32 frame;

    if (fn_8011921C()->unk_0x4 != 14) {
        return;
    }

    frame = fn_8011921C()->unk_0x8;
    switch (self->unk_0x238) {
    case 0:
        if (frame == lbl_80465204[5]) {
            fn_80132454(self, 5);
        } else if (frame == lbl_80465204[6]) {
            fn_80132454(self, 6);
        } else if (frame == lbl_80465204[7]) {
            fn_80132454(self, 7);
        } else if (frame == lbl_80465204[8]) {
            fn_80132454(self, 8);
        } else if (frame == lbl_80465204[9]) {
            fn_80132454(self, 9);
        } else if (frame == lbl_80465204[10]) {
            fn_80132454(self, 10);
        } else if (frame == lbl_80465204[11]) {
            fn_80132454(self, 11);
        } else if (frame == lbl_80465204[12]) {
            fn_80132454(self, 12);
        } else if (frame == lbl_80465204[13]) {
            fn_80132454(self, 13);
        } else if (frame == lbl_80465204[14]) {
            fn_80132454(self, 14);
        } else if (frame == lbl_80465204[15]) {
            fn_80132454(self, 15);
        } else if (frame == lbl_80465204[16]) {
            fn_80132454(self, 16);
        } else if (frame == lbl_80465204[17]) {
            fn_80132454(self, 17);
        } else if (frame == lbl_80465204[18]) {
            fn_80132454(self, 18);
        } else if (frame == lbl_80465204[19]) {
            fn_80132454(self, 19);
        } else if (frame == lbl_80465204[20]) {
            fn_80132454(self, 20);
        } else if (frame == lbl_80465204[21]) {
            fn_80132454(self, 21);
        }
        break;
    case 1:
        if (frame == lbl_80465204[4]) {
            fn_80132454(self, 4);
        } else if (frame == lbl_80465204[5]) {
            fn_80132454(self, 5);
        } else if (frame == lbl_80465204[6]) {
            fn_80132454(self, 6);
        } else if (frame == lbl_80465204[22]) {
            fn_80132454(self, 22);
        } else if (frame == lbl_80465204[23]) {
            fn_80132454(self, 19);
        } else if (frame == lbl_80465204[24]) {
            fn_80132454(self, 20);
        } else if (frame == lbl_80465204[25]) {
            fn_80132454(self, 25);
        }
        break;
    }
}
