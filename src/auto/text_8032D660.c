// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8032D660 UnkStruct_8032D660;

typedef struct UnkVtable_8032D660 {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ u8 (*unk_0x34)(UnkStruct_8032D660* self);
} UnkVtable_8032D660;

struct UnkStruct_8032D660 {
    /* 0x000 */ UnkVtable_8032D660* vtable;
    /* 0x004 */ u8 unk_0x004[0x90];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x1EA];
    /* 0x280 */ u8 unk_0x280;
};
