// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_803D6AE8 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230; /* state */
    /* 0x234 */ u8 unk_0x234[0xD];
    /* 0x241 */ u8 unk_0x241[4]; /* per player */
} UnkStruct_803D6AE8;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkClass_8053AED0 {
    /* 0x00 */ u8 unk_0x00[0xDC];
    /* 0xDC */ u8 unk_0xDC; /* flags */
} UnkClass_8053AED0;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

u8 fn_802300EC(s32 index);
s32 fn_80230AD4(s32 index);
u8 fn_80236B50(s32 index);

