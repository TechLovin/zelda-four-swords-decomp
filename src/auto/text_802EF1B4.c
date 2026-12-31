// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802EF1B4 UnkStruct_802EF1B4;

typedef struct UnkVtable_802EF1B4 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ void (*unk_0x14)(UnkStruct_802EF1B4* self);
} UnkVtable_802EF1B4;

struct UnkStruct_802EF1B4 {
    /* 0x000 */ UnkVtable_802EF1B4* vtable;
    /* 0x004 */ u8 unk_0x004[0x90 - 0x4];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
};

void* fn_802D6A9C(void);
