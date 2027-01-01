// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* same object as in text_8039CDF8.c */
typedef struct UnkStruct_8039D0DC {
    /* 0x000 */ u8 unk_0x000[0x2C0];
    /* 0x2C0 */ char* unk_0x2C0;
    /* 0x2C4 */ char* unk_0x2C4;
    /* 0x2C8 */ u8 unk_0x2C8[0x8];
    /* 0x2D0 */ s32 unk_0x2D0;
} UnkStruct_8039D0DC;

extern "C" {
extern const char lbl_80475768[]; /* string pool of the original file */
extern const char lbl_805432A8[7]; /* " Cucco" */
extern const char lbl_805432B0[8]; /* " Cuccos" */
extern const char lbl_80543254[7]; /* " baddy" */
extern const char lbl_8054325C[6]; /* " time" */
extern const char lbl_80543264[7]; /* " times" */
extern const char lbl_8054326C[8]; /* " system" */
extern const char lbl_80543274[7]; /* " thief" */
extern const char lbl_8054327C[6]; /* " mole" */
extern const char lbl_80543284[7]; /* " moles" */
extern const char lbl_8054328C[8]; /* " return" */

char* fn_8006D950(char* dst, const char* src); /* strcat */
}

extern "C" void fn_8039C630(UnkStruct_8039D0DC* self, u8 kind, s32 count) {
    const char* strings = lbl_80475768;

    switch (kind) {
        case 0:
            break;
        case 1:
            if (count == 1) {
                fn_8006D950(self->unk_0x2C0, strings + 0x788);
                fn_8006D950(self->unk_0x2C4, strings + 0x788);
                self->unk_0x2D0 += 10;
            } else {
                fn_8006D950(self->unk_0x2C0, strings + 0x794);
                fn_8006D950(self->unk_0x2C4, strings + 0x794);
                self->unk_0x2D0 += 11;
            }
            break;
        case 2:
            if (count == 1) {
                fn_8006D950(self->unk_0x2C0, lbl_805432A8);
                fn_8006D950(self->unk_0x2C4, lbl_805432A8);
                self->unk_0x2D0 += 6;
            } else {
                fn_8006D950(self->unk_0x2C0, lbl_805432B0);
                fn_8006D950(self->unk_0x2C4, lbl_805432B0);
                self->unk_0x2D0 += 6;
            }
            break;
        case 3:
            if (count == 1) {
                fn_8006D950(self->unk_0x2C0, lbl_80543254);
                fn_8006D950(self->unk_0x2C4, lbl_80543254);
                self->unk_0x2D0 += 6;
            } else {
                fn_8006D950(self->unk_0x2C0, strings + 0x7A0);
                fn_8006D950(self->unk_0x2C4, strings + 0x7A0);
                self->unk_0x2D0 += 8;
            }
            break;
        case 4:
            if (count == 1) {
                fn_8006D950(self->unk_0x2C0, lbl_8054325C);
                fn_8006D950(self->unk_0x2C4, lbl_8054325C);
                self->unk_0x2D0 += 5;
            } else {
                fn_8006D950(self->unk_0x2C0, lbl_80543264);
                fn_8006D950(self->unk_0x2C4, lbl_80543264);
                self->unk_0x2D0 += 6;
            }
            break;
        case 5:
            if (count == 1) {
                fn_8006D950(self->unk_0x2C0, lbl_8054326C);
                fn_8006D950(self->unk_0x2C4, lbl_8054326C);
                self->unk_0x2D0 += 7;
            } else {
                fn_8006D950(self->unk_0x2C0, strings + 0x7AC);
                fn_8006D950(self->unk_0x2C4, strings + 0x7AC);
                self->unk_0x2D0 += 8;
            }
            break;
        case 6:
            if (count == 1) {
                fn_8006D950(self->unk_0x2C0, lbl_80543274);
                fn_8006D950(self->unk_0x2C4, lbl_80543274);
                self->unk_0x2D0 += 6;
            } else {
                fn_8006D950(self->unk_0x2C0, strings + 0x7B8);
                fn_8006D950(self->unk_0x2C4, strings + 0x7B8);
                self->unk_0x2D0 += 8;
            }
            break;
        case 7:
            if (count == 1) {
                fn_8006D950(self->unk_0x2C0, lbl_8054327C);
                fn_8006D950(self->unk_0x2C4, lbl_8054327C);
                self->unk_0x2D0 += 5;
            } else {
                fn_8006D950(self->unk_0x2C0, lbl_80543284);
                fn_8006D950(self->unk_0x2C4, lbl_80543284);
                self->unk_0x2D0 += 6;
            }
            break;
        case 8:
            if (count == 1) {
                fn_8006D950(self->unk_0x2C0, lbl_8054328C);
                fn_8006D950(self->unk_0x2C4, lbl_8054328C);
                self->unk_0x2D0 += 7;
            } else {
                fn_8006D950(self->unk_0x2C0, strings + 0x7C4);
                fn_8006D950(self->unk_0x2C4, strings + 0x7C4);
                self->unk_0x2D0 += 8;
            }
            break;
        case 9:
            if (count == 1) {
                fn_8006D950(self->unk_0x2C0, strings + 0x7D0);
                fn_8006D950(self->unk_0x2C4, strings + 0x7D0);
                self->unk_0x2D0 += 7;
            } else {
                fn_8006D950(self->unk_0x2C0, strings + 0x7E0);
                fn_8006D950(self->unk_0x2C4, strings + 0x7E0);
                self->unk_0x2D0 += 8;
            }
            break;
    }
}
