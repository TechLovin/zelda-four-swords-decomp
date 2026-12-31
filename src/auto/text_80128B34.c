// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8011921C {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 unk_0x2;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
} UnkClass_8011921C;

typedef struct UnkStruct_80128F10 UnkStruct_80128F10;

extern const s32 lbl_80464FC0[11]; /* start frame of each state (inferred) */

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80128728(UnkStruct_80128F10* self, u32 state);

void fn_80128B34(UnkStruct_80128F10* self) {
    if (fn_8011921C()->unk_0x4 == 12) {
        s32 frame = fn_8011921C()->unk_0x8;

        if (frame == lbl_80464FC0[1]) {
            fn_80128728(self, 1);
        } else if (frame == lbl_80464FC0[4]) {
            fn_80128728(self, 4);
        } else if (frame == lbl_80464FC0[5]) {
            fn_80128728(self, 5);
        } else if (frame == lbl_80464FC0[6]) {
            fn_80128728(self, 6);
        } else if (frame == lbl_80464FC0[7]) {
            fn_80128728(self, 7);
        } else if (frame == lbl_80464FC0[8]) {
            fn_80128728(self, 8);
        } else if (frame == lbl_80464FC0[9]) {
            fn_80128728(self, 9);
        } else if (frame == lbl_80464FC0[10]) {
            fn_80128728(self, 10);
        }
    }
}
