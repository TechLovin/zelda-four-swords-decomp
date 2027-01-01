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
