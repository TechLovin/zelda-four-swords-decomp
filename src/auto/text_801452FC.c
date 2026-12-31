// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801452FC {
    /* 0x000 */ u8 unk_0x0[0x98];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x9C[0x230 - 0x9C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 unk_0x244;
} UnkActor_801452FC;

extern const char lbl_80465BA8[];
extern const f32 lbl_8053D020;

void fn_801F06F0(UnkActor_801452FC* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

