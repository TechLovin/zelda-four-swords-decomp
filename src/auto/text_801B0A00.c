// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801B0A00 {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ s32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x24C - 0x94];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
} UnkActor_801B0A00;

extern const char lbl_804690C8[];
extern const f32 lbl_8053E8E0;

void fn_801F06F0(UnkActor_801B0A00* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
