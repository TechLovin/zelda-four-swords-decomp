// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

char* fn_8006D950(char* dst, const char* src); /* strcat */

extern const f32 lbl_80543AF8; /* 0.0f */

extern const char lbl_8048F390[]; /* string pool of the original file */
extern const char lbl_80543B3C[8]; /* " Cuccos" */
extern const char lbl_80543B44[7]; /* " Cucco" */
extern const char lbl_80543B4C[7]; /* " baddy" */
extern const char lbl_80543B54[7]; /* " times" */
extern const char lbl_80543B5C[6]; /* " time" */
extern const char lbl_80543B64[8]; /* " system" */
extern const char lbl_80543B6C[8]; /* " theves" */
extern const char lbl_80543B74[7]; /* " thief" */
extern const char lbl_80543B7C[7]; /* " moles" */
extern const char lbl_80543B84[6]; /* " mole" */
extern const char lbl_80543B8C[8]; /* " return" */

#pragma exceptions on

f32 fn_80430368(void* self, u8 kind, s32 count, char* text) {
    const char* strings = lbl_8048F390;

    switch (kind) {
        case 0:
            break;
        case 1:
            if (count != 1) {
                fn_8006D950(text, strings + 0x38);
            } else {
                fn_8006D950(text, strings + 0x44);
            }
            break;
        case 2:
            if (count != 1) {
                fn_8006D950(text, lbl_80543B3C);
            } else {
                fn_8006D950(text, lbl_80543B44);
            }
            break;
        case 3:
            if (count != 1) {
                fn_8006D950(text, strings + 0x50);
            } else {
                fn_8006D950(text, lbl_80543B4C);
            }
            break;
        case 4:
            if (count != 1) {
                fn_8006D950(text, lbl_80543B54);
            } else {
                fn_8006D950(text, lbl_80543B5C);
            }
            break;
        case 5:
            if (count != 1) {
                fn_8006D950(text, strings + 0x5C);
            } else {
                fn_8006D950(text, lbl_80543B64);
            }
            break;
        case 6:
            if (count != 1) {
                fn_8006D950(text, lbl_80543B6C);
            } else {
                fn_8006D950(text, lbl_80543B74);
            }
            break;
        case 7:
            if (count != 1) {
                fn_8006D950(text, lbl_80543B7C);
            } else {
                fn_8006D950(text, lbl_80543B84);
            }
            break;
        case 8:
            if (count != 1) {
                fn_8006D950(text, strings + 0x68);
            } else {
                fn_8006D950(text, lbl_80543B8C);
            }
            break;
        case 9:
            if (count != 1) {
                fn_8006D950(text, strings + 0x74);
            } else {
                fn_8006D950(text, strings + 0x84);
            }
            break;
    }
    return lbl_80543AF8;
}
