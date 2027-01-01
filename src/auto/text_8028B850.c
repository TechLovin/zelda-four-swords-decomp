// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8028B850 UnkActor_8028B850;

typedef struct UnkVtable_8028B850 {
    /* 0x00 */ u8 pad_0x0[0x34];
    /* 0x34 */ u8 (*unk_0x34)(UnkActor_8028B850* self);
} UnkVtable_8028B850;

struct UnkActor_8028B850 {
    /* 0x000 */ UnkVtable_8028B850* vtable;
    /* 0x004 */ u8 pad_0x4[0x8C];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 pad_0x94[0x19C];
    /* 0x230 */ s32 unk_0x230; // frame counter, up to 600
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 pad_0x235[0x7];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 pad_0x240[0xC];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250; // TRUE when fn_80303750 is false for all four players
    /* 0x251 */ u8 pad_0x251[0x7];
    /* 0x258 */ s32 unk_0x258;
};

u8 fn_80303750(s32 player);
