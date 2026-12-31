// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

/* A layout pane and its movement (see fn_80402940). */
typedef struct UnkPaneMove {
    /* 0x00 */ u8 unk_0x0[0x26];
    /* 0x26 */ s16 unk_0x26;
} UnkPaneMove;

/* Same object as in text_8040F288.c. */
typedef struct UnkStruct_8040F288 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ void* unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x278 - 0x8];
    /* 0x278 */ UnkPaneMove* unk_0x278[3][5];
    /* 0x2B4 */ u8 unk_0x2B4[0x340 - 0x2B4];
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ u8 unk_0x344[0x350 - 0x344];
    /* 0x350 */ s32 unk_0x350; // state
    /* 0x354 */ u8 unk_0x354[0x42C - 0x354];
    /* 0x42C */ s16 unk_0x42C; // frame counter
    /* 0x42E */ u8 unk_0x42E[0x658 - 0x42E];
    /* 0x658 */ u8 unk_0x658;
    /* 0x659 */ u8 unk_0x659[0x65D - 0x659];
    /* 0x65D */ u8 unk_0x65D;
    /* 0x65E */ u8 unk_0x65E[0x664 - 0x65E];
    /* 0x664 */ u8 unk_0x664;
} UnkStruct_8040F288;

extern void* lbl_8053AF80;

u8 fn_80404270(UnkStruct_8040F288* self, s32 arg1);
void fn_804446F0(void* arg0, s32 arg1);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_8040E298(UnkStruct_8040F288* self) {
    s32 i;
    s32 j;

    self->unk_0x42C++;
    if (self->unk_0x42C > 60) {
        if (self->unk_0x664 != 0) {
            self->unk_0x664 = 2;
            self->unk_0x350 = 6;
        } else if (fn_80404270(self, self->unk_0x340)) {
            self->unk_0x658 = 1;
            self->unk_0x350 = 16;
            if (self->unk_0x65D == 1) {
                for (i = 0; i < 3; i++) {
                    for (j = 0; j < 5; j++) {
                        self->unk_0x278[i][j]->unk_0x26 = 0;
                        self->unk_0x65D = 0;
                    }
                }
            }
            fn_804446F0(self->unk_0x4, 0);
            fn_80458880(lbl_8053AF80, 0x56, -1);
        } else {
            self->unk_0x350 = 21;
        }
    }
}
