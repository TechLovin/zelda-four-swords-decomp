// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObj_80120F68 UnkObj_80120F68;

typedef struct UnkVtbl_80120F68 {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ u8 (*unk_0x58)(UnkObj_80120F68* self);
} UnkVtbl_80120F68;

struct UnkObj_80120F68 {
    /* 0x000 */ UnkVtbl_80120F68* vtbl;
    /* 0x004 */ u8 unk_0x004[0x338];
    /* 0x33C */ s32 unk_0x33C;
};
