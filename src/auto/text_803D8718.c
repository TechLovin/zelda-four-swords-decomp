// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_8053AD68 {
    /* 0x00 */ u8 unk_0x00[0x1D];
    /* 0x1D */ u8 unk_0x1D;
} UnkStruct_8053AD68;

typedef struct UnkStruct_803D8718 {
    /* 0x00 */ u8 unk_0x00[0x76];
    /* 0x76 */ u8 unk_0x76; // state
    /* 0x77 */ u8 unk_0x77; // fades between 0 and 255
} UnkStruct_803D8718;

extern UnkStruct_8053AD68* lbl_8053AD68;

void fn_803D75B0(UnkStruct_803D8718* self);

