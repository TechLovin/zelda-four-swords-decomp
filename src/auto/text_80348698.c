// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80348698 UnkStruct_80348698;

typedef struct UnkVtable_80348698 {
    /* 0x00 */ u8 unk_0x0[0x14];
    /* 0x14 */ void (*unk_0x14)(UnkStruct_80348698* self);
} UnkVtable_80348698;

struct UnkStruct_80348698 {
    /* 0x000 */ UnkVtable_80348698* vtable;
    /* 0x004 */ u8 unk_0x4[0x90 - 0x4];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248;
};

void* fn_802D6A9C(void);
u8 fn_802D800C(void* manager, s32 id);
